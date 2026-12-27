<!-- source-language: zh-CN -->
[English](README.en.md) · [Project-CMCC-M811](https://github.com/Project-CMCC-M811) · [14.1 状态](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/README.md) · [构建说明](https://github.com/Project-CMCC-M811/LineageOS/blob/main/versions/14.1/BUILD.md)

# CMCC M811 · Linux 3.4

**非官方实验源码。LT7423 V1 样机严重发热，原因未明。暂停上电，请勿刷写。**

## LineageOS 14.1 配套

| 项目 | 位置 |
|---|---|
| 平台内路径 | `kernel/cmcc/m811` |
| 基础配置 | [m811_experimental_defconfig](arch/arm/configs/m811_experimental_defconfig) |
| 试编附加配置 | [m811_p1d.config](arch/arm/configs/m811_p1d.config) |
| 温度表 | 平台目录同级的 `m811-build-inputs/kernel/m811-thermistor.inc` |

按产品固定清单取得机型和 Vendor 仓。先用[提取工具](https://github.com/Project-CMCC-M811/android_vendor_cmcc_m811)离线生成温度表，机型编译规则通过 `KCFLAGS` 指定其目录。请勿提交提取数据。

## 来源与许可

基于 [LineageOS 的 LG MSM8226 内核](https://github.com/LineageOS/android_kernel_lge_msm8226/commit/bf756279493c2cc4656b784afa29822b30838e98)，保留该提交可达的上游历史、[原始说明](README)、[许可](COPYING)和带日期的修改说明。分发审查尚未完成，无独立内核安装包。

寒辰提供样机并实测。OpenAI Codex 与 DeepSeek Flash 参与适配。
