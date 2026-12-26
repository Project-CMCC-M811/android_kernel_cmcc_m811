<!-- source-language: zh-CN -->
[简体中文](README.md) · [Project-CMCC-M811](https://github.com/Project-CMCC-M811)

# CMCC M811 · Linux 3.4

**Unofficial experimental source. Severe heat on an LT7423 v1 unit remains unexplained. Keep it powered off. Do not flash.**

For LineageOS 14.1, use `kernel/cmcc/m811` and [m811_experimental_defconfig](arch/arm/configs/m811_experimental_defconfig). Match the device and extractor revisions in `android_local_manifests/m811-14.1.xml`. Follow `vendor/cmcc/m811/README.en.md` offline first. Device rules use KCFLAGS to include `m811-build-inputs/kernel/m811-thermistor.inc` beside the platform checkout. Never commit the extracted data.

Based on [LineageOS's LG MSM8226 kernel](https://github.com/LineageOS/android_kernel_lge_msm8226) at `bf756279493c2cc4656b784afa29822b30838e98`. HanChen provided the device and testing. OpenAI Codex and DeepSeek Flash contributed to the port. See the original [README](README) and [license](COPYING). The history reachable from the base is retained. Changes carry dated notices. Distribution review is pending. No standalone image is offered.

Planned links for the coordinated release · [14.1 status](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/README.en.md) · [Build notes](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/BUILD.en.md)
