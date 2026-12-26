/* M811 changes (notice prepared 2026-12-26 by OpenAI Codex):
 * OpenAI Codex - 2026-12-20, 2026-12-21
 */
/* Copyright (c) 2012-2014, The Linux Foundation. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/err.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/i2c/i2c-qup.h>
#include <linux/gpio.h>
#include <linux/irq.h>
#include <linux/irqdomain.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/of_fdt.h>
#include <linux/of_irq.h>
#include <linux/memory.h>
#include <linux/regulator/cpr-regulator.h>
#include <linux/regulator/fan53555.h>
#include <linux/regulator/onsemi-ncp6335d.h>
#include <linux/regulator/qpnp-regulator.h>
#include <linux/msm_tsens.h>
#include <asm/mach/map.h>
#include <asm/hardware/gic.h>
#include <asm/mach/arch.h>
#include <asm/mach/time.h>
#include <mach/board.h>
#include <mach/msm_bus.h>
#include <mach/gpiomux.h>
#include <mach/msm_iomap.h>
#include <mach/restart.h>
#ifdef CONFIG_ION_MSM
#include <mach/ion.h>
#endif
#include <mach/msm_memtypes.h>
#include <mach/socinfo.h>
#include <mach/board.h>
#include <mach/clk-provider.h>
#include <mach/msm_smd.h>
#include <mach/rpm-smd.h>
#include <mach/rpm-regulator-smd.h>
#include <mach/msm_smem.h>
#include <linux/msm_thermal.h>
#include "board-dt.h"
#include "clock.h"
#include "platsmp.h"
#include "spm.h"
#include "pm.h"
#include "modem_notifier.h"
#include "spm-regulator.h"

static struct memtype_reserve msm8226_reserve_table[] __initdata = {
	[MEMTYPE_SMI] = {
	},
	[MEMTYPE_EBI0] = {
		.flags	=	MEMTYPE_FLAGS_1M_ALIGN,
	},
	[MEMTYPE_EBI1] = {
		.flags	=	MEMTYPE_FLAGS_1M_ALIGN,
	},
};

#ifdef CONFIG_M811_CAPTURE_PROBE
#include <linux/initrd.h>
#include <linux/memblock.h>
#include <linux/persistent_ram.h>

/* M811 diagnostic image only. No partition I/O. OpenAI Codex */
#define M811_POOL_BASE    0x3f300000
#define M811_LOG_BASE     0x3ff00000
#define M811_LOG_GUARD    0x00100000
#define M811_LOG_SIZE     0x00020000
#define M811_POOL_SIZE    (M811_LOG_BASE - M811_POOL_BASE)

static bool m811_requested __initdata;
static bool m811_reserved __initdata;
static bool m811_ready __initdata;
static struct persistent_ram_descriptor m811_desc = {
	.name = "ram_console",
	.size = M811_LOG_SIZE,
};
static struct persistent_ram m811_ram = {
	.start = M811_LOG_BASE,
	.size = M811_LOG_SIZE,
	.num_descs = 1,
	.descs = &m811_desc,
};

static int __init m811_request_capture(char *arg)
{
	m811_requested = arg && !strcmp(arg, "rc1");
	return 0;
}
early_param("m811_capture", m811_request_capture);

static int __init m811_check_fb(unsigned long node, const char *name,
			      int depth, void *data)
{
	const __be32 *size;
	unsigned long len;
	int *matches = data;

	if (!of_flat_dt_is_compatible(node, "qcom,mdss-fb"))
		return 0;
	size = of_get_flat_dt_prop(node, "qcom,memory-reservation-size", &len);
	if (size && len == 4 && be32_to_cpup(size) == 0x800000 &&
	    !of_get_flat_dt_prop(node, "linux,contiguous-region", NULL))
		(*matches)++;
	return 0;
}

static void __init m811_prepare_capture(void)
{
	static const char expected[] = "lt7423 board, m811 product";
	struct memtype_reserve *pool = &msm8226_reserve_table[MEMTYPE_EBI1];
	const char *model;
	unsigned long len, root;
	int matches = 0;

	if (!m811_requested || initrd_start != __phys_to_virt(0x02000000) ||
	    initrd_end != initrd_start + 578)
		return;
	root = of_get_flat_dt_root();
	model = of_get_flat_dt_prop(root, "model", &len);
	if (!model || len != sizeof(expected) || memcmp(model, expected, len) ||
	    !of_flat_dt_is_compatible(root, "qcom,msm8926-qrd"))
		return;
	of_scan_flat_dt(m811_check_fb, &matches);
	/* Only the pinned tree: audio 0x314000, FB 8 MiB, RTB 1 MiB.
	 * This MDSS path uses system ION. Keep the pool base and separate
	 * the last MiB from both the pool and the ordinary page allocator.
	 */
	if (matches != 1 || pool->size != 0xc14000 ||
	    pool->flags != MEMTYPE_FLAGS_1M_ALIGN ||
	    memblock_end_of_DRAM() != M811_LOG_BASE + M811_LOG_GUARD ||
	    !memblock_is_region_memory(M811_POOL_BASE, 0xd00000) ||
	    memblock_is_region_reserved(M811_POOL_BASE, 0xd00000))
		return;
	if (memblock_reserve(M811_LOG_BASE, M811_LOG_GUARD))
		return;
	pool->size = M811_POOL_SIZE;
	m811_reserved = true;
}

static void __init m811_finish_capture(void)
{
	struct memtype_reserve *pool = &msm8226_reserve_table[MEMTYPE_EBI1];

	if (!m811_reserved || pool->start != M811_POOL_BASE ||
	    pool->size != M811_POOL_SIZE ||
	    !memblock_is_region_memory(M811_LOG_BASE, M811_LOG_GUARD) ||
	    !memblock_is_region_reserved(M811_LOG_BASE, M811_LOG_GUARD))
		return;
	if (!persistent_ram_early_init(&m811_ram))
		m811_ready = true;
}

static int __init m811_register_console(void)
{
	struct platform_device *pdev;

	if (!m811_ready)
		return 0;
	pdev = platform_device_register_simple("ram_console", -1, NULL, 0);
	if (IS_ERR(pdev))
		return PTR_ERR(pdev);
	pr_info("M811 diagnostic rc1: console device registered\n");
	return 0;
}
postcore_initcall(m811_register_console);
#endif

static int msm8226_paddr_to_memtype(unsigned int paddr)
{
	return MEMTYPE_EBI1;
}

static struct of_dev_auxdata msm_hsic_host_adata[] = {
	OF_DEV_AUXDATA("qcom,hsic-host", 0xF9A00000, "msm_hsic_host", NULL),
	{}
};

static struct of_dev_auxdata msm8226_auxdata_lookup[] __initdata = {
	OF_DEV_AUXDATA("qcom,msm-sdcc", 0xF9824000, \
			"msm_sdcc.1", NULL),
	OF_DEV_AUXDATA("qcom,msm-sdcc", 0xF98A4000, \
			"msm_sdcc.2", NULL),
	OF_DEV_AUXDATA("qcom,msm-sdcc", 0xF9864000, \
			"msm_sdcc.3", NULL),
	OF_DEV_AUXDATA("qcom,sdhci-msm", 0xF9824900, \
			"msm_sdcc.1", NULL),
	OF_DEV_AUXDATA("qcom,sdhci-msm", 0xF98A4900, \
			"msm_sdcc.2", NULL),
	OF_DEV_AUXDATA("qcom,sdhci-msm", 0xF9864900, \
			"msm_sdcc.3", NULL),
	OF_DEV_AUXDATA("qcom,hsic-host", 0xF9A00000, "msm_hsic_host", NULL),
	OF_DEV_AUXDATA("qcom,hsic-smsc-hub", 0, "msm_smsc_hub",
			msm_hsic_host_adata),

	{}
};

static struct reserve_info msm8226_reserve_info __initdata = {
	.memtype_reserve_table = msm8226_reserve_table,
	.paddr_to_memtype = msm8226_paddr_to_memtype,
};

static void __init msm8226_early_memory(void)
{
	reserve_info = &msm8226_reserve_info;
	of_scan_flat_dt(dt_scan_for_memory_hole, msm8226_reserve_table);
}

static void __init msm8226_reserve(void)
{
	reserve_info = &msm8226_reserve_info;
	of_scan_flat_dt(dt_scan_for_memory_reserve, msm8226_reserve_table);
#ifdef CONFIG_M811_CAPTURE_PROBE
	m811_prepare_capture();
#endif
	msm_reserve();
#ifdef CONFIG_M811_CAPTURE_PROBE
	m811_finish_capture();
#endif
}

/*
 * Used to satisfy dependencies for devices that need to be
 * run early or in a particular order. Most likely your device doesn't fall
 * into this category, and thus the driver should not be added here. The
 * EPROBE_DEFER can satisfy most dependency problems.
 */
void __init msm8226_add_drivers(void)
{
	msm_smem_init();
	msm_init_modem_notifier_list();
	msm_smd_init();
	msm_rpm_driver_init();
	msm_spm_device_init();
	msm_pm_sleep_status_init();
	rpm_regulator_smd_driver_init();
	qpnp_regulator_init();
	spm_regulator_init();
	if (of_board_is_rumi())
		msm_clock_init(&msm8226_rumi_clock_init_data);
	else
		msm_clock_init(&msm8226_clock_init_data);
	msm_bus_fabric_init_driver();
	qup_i2c_init_driver();
	ncp6335d_regulator_init();
	fan53555_regulator_init();
	cpr_regulator_init();
	tsens_tm_init_driver();
	msm_thermal_device_init();
}

void __init msm8226_init(void)
{
	struct of_dev_auxdata *adata = msm8226_auxdata_lookup;

	if (socinfo_init() < 0)
		pr_err("%s: socinfo_init() failed\n", __func__);

	msm8226_init_gpiomux();
#ifdef CONFIG_M811_LEGACY_DISPLAY
	m811_display_init();
#endif
	board_dt_populate(adata);
	msm8226_add_drivers();
}

static const char *const msm8226_dt_match[] __initconst = {
	"qcom,msm8226",
	"qcom,msm8926",
	"qcom,apq8026",
	NULL
};

DT_MACHINE_START(MSM8226_DT, "Qualcomm MSM 8x26 / MSM 8x28 (Flattened Device Tree)")
	.map_io = msm_map_msm8226_io,
	.init_irq = msm_dt_init_irq,
	.init_machine = msm8226_init,
	.handle_irq = gic_handle_irq,
	.timer = &msm_dt_timer,
	.dt_compat = msm8226_dt_match,
	.reserve = msm8226_reserve,
	.init_very_early = msm8226_early_memory,
	.restart = msm_restart,
	.smp = &arm_smp_ops,
MACHINE_END
