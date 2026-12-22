#!/usr/bin/env bash
# 使用 bash 解释器运行本脚本（通过 env 查找 bash 路径）

set -euo pipefail
# -e：任意命令返回非 0 立即退出
# -u：引用未定义变量立即退出
# -o pipefail：管道中任一命令失败则整个管道失败

# 批量 git clone（可替换仓库名/前缀/branch）
#
# 用法示例（直接执行，使用脚本内默认配置）：
#   ./batch_clone.sh
#
# 用法示例（通过环境变量覆盖配置）：
#   BASE_URL='ssh://user@host:29418/vendor/xring/android-kernel' \
#   BRANCH='franklin_c01_opensource_release' \
#   REPOS='xring-configs xring-foo xring-bar' \
#   DEST_DIR='/path/to/dir' \
#   ./batch_clone.sh


BASE_URL="${BASE_URL:-ssh://v-lijiangtao3@git.mioffice.cn:29418}"
# 仓库 URL 前缀：最终会拼接成 "${BASE_URL}/${repo}" 用于 git clone

BRANCH="${BRANCH:-bsp-lhasa-x-oss}"
# 要拉取的分支名（git clone -b <branch>）

# 方式1：在这里写默认仓库列表（只写仓库名，不要包含 BASE_URL）
REPOS_DEFAULT=(
"platform/vendor/xiaomi/proprietary/touch/touch_driver"
"platform/vendor/xring/android-kernel/xiaomi-modules/mi_dynamic_readahead"
"platform/vendor/xring/android-kernel/xiaomi-modules/mi_led"
"vendor/xiaomi/proprietory/consumerir"
"vendor/xiaomi/proprietory/sensor/hall"
"platform/vendor/xiaomi/kernel_module/mi_thermal"
"platform/vendor/xiaomi/kernel_module/mi_net"
"platform/vendor/xiaomi/proprietary/mifingerprint/driver"
"platform/vendor/xiaomi/kernelmodule/audio"
"platform/vendor/xiaomi/proprietary/keyboard_driver"
"platform/vendor/xiaomi/kernel_module/perf_helper"
"platform/vendor/xiaomi/kernelmodule/hwid"
  # "repo2"
  # "repo3"
)
# 默认要拉取的仓库名数组（可按需增删）

# 方式2：通过环境变量 REPOS 传入仓库列表（空格分隔）
# 示例：REPOS='xring-configs repo2 repo3'
if [[ -n "${REPOS:-}" ]]; then
  # 如果 REPOS 环境变量非空，则优先使用环境变量提供的仓库列表

  # shellcheck disable=SC2206
  # 关闭 shellcheck 对“按空格拆分数组”的告警（我们这里就是需要这个行为）

  REPOS_LIST=(${REPOS})
  # 将 REPOS（空格分隔字符串）拆分成 bash 数组 REPOS_LIST
else
  # 如果未提供 REPOS 环境变量，则使用脚本内默认仓库列表

  REPOS_LIST=("${REPOS_DEFAULT[@]}")
  # 将默认数组拷贝到 REPOS_LIST
fi

DEST_DIR="${DEST_DIR:-.}"
# 目标目录：所有仓库会 clone 到这个目录下（默认当前目录）

echo "BASE_URL:  ${BASE_URL}"
# 打印当前使用的 BASE_URL 配置

echo "BRANCH:    ${BRANCH}"
# 打印当前使用的 BRANCH 配置

echo "DEST_DIR:  ${DEST_DIR}"
# 打印当前使用的目标目录

echo "REPOS:     ${REPOS_LIST[*]}"
# 打印本次要拉取的仓库列表

echo
# 打印一个空行增强可读性

mkdir -p "${DEST_DIR}"
# 如果目标目录不存在则创建（已存在则不报错）

cd "${DEST_DIR}"
# 进入目标目录，后续 clone 会在该目录下生成各仓库文件夹

for repo in "${REPOS_LIST[@]}"; do
  # 遍历仓库列表，逐个执行 clone

  url="${BASE_URL}/${repo}"
  # 拼接出完整仓库 URL

  if [[ -d "${repo}/.git" ]]; then
    # 如果仓库目录已存在且包含 .git（说明已 clone 过）

    echo "[SKIP] ${repo} already exists"
    # 提示跳过

    continue
    # 跳到下一个仓库
  fi

  echo "[CLONE] ${url}  (branch: ${BRANCH})"
  # 打印正在拉取的仓库与分支

  git clone "${url}" -b "${BRANCH}"
  # 执行 git clone 并指定分支

done
# for 循环结束

echo
# 打印空行

echo "Done."
# 打印完成提示
