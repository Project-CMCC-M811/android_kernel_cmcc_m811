/* M811 changes (notice prepared 2026-12-26 by OpenAI Codex):
 * OpenAI Codex - 2026-12-21
 */
/* CMCC M811 factory display bindings. OpenAI Codex, GPL-2.0-only. */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/string.h>
#include "board-dt.h"

/*
 * Values follow arch/arm/boot/dts/msm8226-mdss.dtsi. Keep the board's own
 * VBIF/MDP register settings, regulators, panel links and GPIOs. Property
 * storage must survive free_initmem(). This runs once, before population.
 */
#define BE(x) cpu_to_be32(x)
#define CELLS(key, ...) { .name = key, \
	.length = sizeof((__be32[]){ __VA_ARGS__ }), \
	.value = (__be32[]){ __VA_ARGS__ } }
#define STRING(key, str) { .name = key, .length = sizeof(str), .value = str }

static struct property mdp_props[] = {
	CELLS("qcom,mdss-pipe-vig-xin-id", BE(0)),
	CELLS("qcom,mdss-pipe-rgb-xin-id", BE(1)),
	CELLS("qcom,mdss-pipe-dma-xin-id", BE(2)),
	CELLS("qcom,mdss-pipe-vig-clk-ctrl-offsets", BE(0x3ac), BE(0), BE(0)),
	CELLS("qcom,mdss-pipe-rgb-clk-ctrl-offsets", BE(0x3ac), BE(4), BE(8)),
	CELLS("qcom,mdss-pipe-dma-clk-ctrl-offsets", BE(0x3ac), BE(8), BE(12)),
	CELLS("qcom,mdss-prefill-outstanding-buffer-bytes", BE(1024)),
	CELLS("qcom,mdss-prefill-y-buffer-bytes", BE(0)),
	CELLS("qcom,mdss-prefill-scaler-buffer-lines-bilinear", BE(2)),
	CELLS("qcom,mdss-prefill-scaler-buffer-lines-caf", BE(4)),
	CELLS("qcom,mdss-prefill-post-scaler-buffer-pixels", BE(0)),
	CELLS("qcom,mdss-prefill-pingpong-buffer-pixels", BE(4096)),
	CELLS("qcom,mdss-prefill-fbc-lines", BE(0)),
	STRING("qcom,msm-bus,name", "mdss_mdp"),
	CELLS("qcom,msm-bus,num-cases", BE(3)),
	CELLS("qcom,msm-bus,num-paths", BE(1)),
	CELLS("qcom,msm-bus,vectors-KBps",
	      BE(22), BE(512), BE(0), BE(0),
	      BE(22), BE(512), BE(0), BE(6400000),
	      BE(22), BE(512), BE(0), BE(6400000)),
	CELLS("qcom,max-bandwidth-low-kbps", BE(1100000)),
	CELLS("qcom,max-bandwidth-high-kbps", BE(1660000)),
	CELLS("qcom,mdss-ab-factor", BE(1), BE(1)),
	CELLS("qcom,mdss-ib-factor", BE(2), BE(1)),
	CELLS("qcom,mdss-clk-factor", BE(5), BE(4)),
	CELLS("qcom,mdss-clk-levels", BE(92310000), BE(100000000),
	      BE(133330000), BE(177780000), BE(200000000)),
	{ .name = "qcom,mdss-no-lut-read" },
};

/* Both resources stay inside the original 0x600-byte window. */
static struct property dsi_regs = CELLS("reg", BE(0xfd922800), BE(0x1f8),
				       BE(0xfd922b00), BE(0x2b0));
static struct property dsi_names = STRING("reg-names", "dsi_ctrl\0dsi_phy");

static const struct property mdp_match[] __initconst = {
	STRING("compatible", "qcom,mdss_mdp"),
	CELLS("reg", BE(0xfd900000), BE(0x22100), BE(0xfd924000), BE(0x1000)),
	CELLS("qcom,max-clk-rate", BE(200000000)),
	CELLS("qcom,mdss-pipe-vig-off", BE(0x1200)),
	CELLS("qcom,mdss-pipe-rgb-off", BE(0x1e00)),
	CELLS("qcom,mdss-pipe-dma-off", BE(0x2a00)),
	CELLS("qcom,mdss-pipe-vig-fetch-id", BE(1)),
	CELLS("qcom,mdss-pipe-rgb-fetch-id", BE(7)),
	CELLS("qcom,mdss-pipe-dma-fetch-id", BE(4)),
	CELLS("qcom,mdss-smp-data", BE(7), BE(4096)),
};

static bool __init matches(struct device_node *node,
			   const struct property *expected)
{
	int len = 0;
	const void *p = of_get_property(node, expected->name, &len);

	return p && len == expected->length && !memcmp(p, expected->value, len);
}

void __init m811_display_init(void)
{
	struct device_node *root = of_find_node_by_path("/");
	struct device_node *mdp, *dsi;
	struct property *reg;
	const char *model;
	unsigned int i;

	if (!root)
		return;
	if (of_property_read_string(root, "model", &model) ||
	    strcmp(model, "lt7423 board, m811 product")) {
		of_node_put(root);
		return;
	}
	of_node_put(root);

	mdp = of_find_node_by_path("/soc/qcom,mdss_mdp@fd900000");
	dsi = of_find_node_by_path("/soc/qcom,mdss_dsi@fd922800");
	if (!mdp || !dsi || !of_device_is_compatible(dsi, "qcom,mdss-dsi-ctrl"))
		goto skip;
	reg = of_find_property(dsi, "reg", NULL);
	if (!reg || of_find_property(dsi, "reg-names", NULL) ||
	    !matches(dsi, &(struct property)CELLS("reg", BE(0xfd922800),
						 BE(0x600))))
		goto skip;
	for (i = 0; i < ARRAY_SIZE(mdp_match); i++)
		if (!matches(mdp, &mdp_match[i]))
			goto skip;
	for (i = 0; i < ARRAY_SIZE(mdp_props); i++)
		if (of_find_property(mdp, mdp_props[i].name, NULL))
			goto skip;

	for (i = 0; i < ARRAY_SIZE(mdp_props); i++)
		if (prom_add_property(mdp, &mdp_props[i]))
			goto undo;
	if (prom_add_property(dsi, &dsi_names))
		goto undo;
	if (prom_update_property(dsi, &dsi_regs, reg)) {
		prom_remove_property(dsi, &dsi_names);
		goto undo;
	}
	pr_info("M811: installed legacy display bindings\n");
	goto out;
undo:
	while (i)
		prom_remove_property(mdp, &mdp_props[--i]);
skip:
	pr_warn("M811: display bindings not installed\n");
out:
	of_node_put(dsi);
	of_node_put(mdp);
}
