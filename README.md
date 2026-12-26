<!-- source-language: zh-CN -->
[English](README.en.md) · [Project-CMCC-M811](https://github.com/Project-CMCC-M811)

# CMCC M811 · Linux 3.4

**非官方实验源码。LT7423 v1 样机严重发热，原因未明。暂停上电，请勿刷写。**

配套 LineageOS 14.1，目录 `kernel/cmcc/m811`，配置 [m811_experimental_defconfig](arch/arm/configs/m811_experimental_defconfig)。按 `android_local_manifests/m811-14.1.xml` 配对机型与提取工具。先按 `vendor/cmcc/m811/README.md` 离线提取。机型规则通过 KCFLAGS 引入平台目录同级的 `m811-build-inputs/kernel/m811-thermistor.inc`。不得提交提取数据。

基于 [LineageOS 的 LG MSM8226 内核](https://github.com/LineageOS/android_kernel_lge_msm8226) 的 `bf756279493c2cc4656b784afa29822b30838e98`。寒辰提供样机和实测，OpenAI Codex 与 DeepSeek Flash 参与适配。保留[原始说明](README)和[许可](COPYING)。保留基线可达的上游历史。修改说明已标注日期。最终分发审查未完成，无独立可刷包。

配套公开后的入口 · [14.1 状态](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/README.md) · [构建说明](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/BUILD.md)
