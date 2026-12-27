<!-- source-language: zh-CN -->
[简体中文](README.md) · [Project-CMCC-M811](https://github.com/Project-CMCC-M811) · [14.1 status](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/README.en.md) · [Build notes](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/BUILD.en.md)

# CMCC M811 · Linux 3.4

**Unofficial experimental sources. Severe heat on an LT7423 V1 unit remains unexplained. Keep it powered off. Do not flash.**

## LineageOS 14.1 integration

| Item | Location |
|---|---|
| Platform path | `kernel/cmcc/m811` |
| Base configuration | [m811_experimental_defconfig](arch/arm/configs/m811_experimental_defconfig) |
| Trial build fragment | [m811_p1d.config](arch/arm/configs/m811_p1d.config) |
| Thermistor table | `m811-build-inputs/kernel/m811-thermistor.inc` beside the platform checkout |

Use the product’s pinned manifests for the device and vendor repositories. Run the [extractor](https://github.com/Project-CMCC-M811/android_vendor_cmcc_m811/blob/cm-14.1/README.en.md) offline first. Device build rules use `KCFLAGS` to include the table directory. Never commit extracted data.

## Origin and license

Based on the [LineageOS LG MSM8226 kernel](https://github.com/LineageOS/android_kernel_lge_msm8226/commit/bf756279493c2cc4656b784afa29822b30838e98). The upstream history reachable from that commit, original [README](README), [license](COPYING) and dated change notices are preserved. Distribution review is pending. There is no standalone kernel package.

HanChen supplied and tested the device. OpenAI Codex and DeepSeek Flash contributed to the port.
