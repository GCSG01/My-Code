# 每天 22:30 自动提交 My-Code

把仓库里的改动以「当天日期」为提交信息提交，例如 `20261104`。
与远端同步时如果出现冲突，一律保留本地版本。

## 文件

| 文件 | 作用 |
| --- | --- |
| `nightly-commit.sh` | 真正的例行任务：暂存 → 提交 → 合并远端（冲突取本地）→ 推送 |
| `install-schedule.sh` | 把任务写进当前用户的 crontab（可重复执行，不会重复添加；`--remove` 移除） |

## 已经装好的定时任务

```
30 22 * * * /usr/bin/env bash '/home/kre/学习资料/My-Code/scripts/nightly-commit.sh'
```

查看：`crontab -l`　移除：`bash scripts/install-schedule.sh --remove`

## 手动跑一次

```bash
bash scripts/nightly-commit.sh            # 正常执行
DRY_RUN=1 bash scripts/nightly-commit.sh  # 只看会提交哪些文件，不改动仓库
SYNC=0 bash scripts/nightly-commit.sh     # 只做本地提交，不连远端
```

## 行为细节

1. `git add -A` 暂存全部改动（`.gitignore` 照常生效）。
2. 没有改动就跳过提交，不会产生空提交。
3. 若有改动，提交信息为 `date +%Y%m%d`。
4. 拉取远端：`git fetch` 后 `git merge -X ours`，冲突内容保留本地；`-X ours` 处理不了的
   新增同名文件、远端改而本地删这类冲突，脚本会逐个取本地版本（本地删除的保持删除）。
5. 推送失败（网络、凭据）只记日志，本地提交照常保留，第二天会再试。
6. 仓库里存在未完成的合并 / 变基，或当前分支不是 `main` 时，脚本会跳过同步，只做本地提交。

## 可调参数（环境变量）

| 变量 | 默认 | 说明 |
| --- | --- | --- |
| `REPO` | 脚本上一级目录 | 仓库路径 |
| `BRANCH` | `main` | 同步的分支 |
| `REMOTE` | `origin` | 远端名 |
| `SYNC` | `1` | 是否 fetch + 合并远端 |
| `PUSH` | `1` | 是否推送 |
| `TIMEOUT` | `60` | 单次网络操作超时秒数 |
| `DRY_RUN` | `0` | 只预览不执行 |

## 日志

`<仓库>/.git/nightly-commit.log`，超过 1MB 自动轮转为 `.log.1`。

## 与 xcpc 工作区合并后的变化（2026-12-08）

My-Code 现在是 XCPC Workstation 工作区根目录（`workspace.toml` 标记根），原先嵌套的
`My-Code/My-Code/` 已并入本仓库根，不再单独存在。定时任务本身不需要改路径，但需要注意：

- `.gitignore` 已加入 `build/` 与 `.xcpc/`，所以 xcpc 生成的 PDF、包构建报告、本地缓存
  **不会**被每晚的 `git add -A` 扫进仓库。
- `problems/**/samples/*.in|*.ans` 被显式放行（全局的 `*.in` 规则对样例目录失效），
  样例是题库源文件，需要提交；`problems/**/tests/` 仍然忽略，避免把大数据集塞进 git。
- 每晚 22:30 仍按原样把仓库改动提交成当天日期，包括 `workspace.toml`、`AGENTS.md`、
  `problems/` 下的 Markdown 与代码。

## 与 VSCode CPH-NG 协作

两边各管一段，靠「同一个源文件 + 同一批测试数据」对接：

| 角色 | 负责 |
| --- | --- |
| Competitive Companion → **CPH-NG** | 浏览器抓题、样例入本地库、单文件运行/调试/对拍 |
| **xcpc** | practice 目录、`samples/` 作为唯一测试来源、批量判题、题库与训练记录 |

### 数据落点

- CPH-NG：`<工作区>/.cph-ng/<相对目录>/<文件名>.bin`（gzip JSON，配置项
  `cph-ng.problem.problemFilePath` 的默认模板就是 `${workspace}/.cph-ng/${relativeDirname}/${basename}.bin`）。
  该目录已被 `.gitignore` 忽略，属于插件私有缓存。
- xcpc：`practice/<group>/<slug>/{main.cpp, meta.toml, samples/NN.in|.ans}`；
  `xcpc run <main.cpp>` 会自动用同目录 `samples/` 判题。

### 桥接脚本

`scripts/cph-xcpc-bridge.py` 在两个方向搬运同一批用例：

```bash
# CPH-NG 里点过 Run 之后，把 .bin 的用例导出成 samples/，再用 xcpc 判
python3 scripts/cph-xcpc-bridge.py export practice/atc/abc282/G/main.cpp
xcpc run practice/atc/abc282/G/main.cpp

# 反过来：把 samples/ 写回 .bin（实验性，会先把旧 .bin 备份成 .bin.bak）
python3 scripts/cph-xcpc-bridge.py import practice/atc/abc282/G/main.cpp
```

### 端口与编译参数

- `cph-ng.companion.listenPort` 当前是 `21257`（`luogu.cphPort` 同步设成 21257），
  而 `xcpc practice listen` 默认 `10043`。同一端口不能被两个进程同时绑定，所以只选一个接收方：
  继续让 CPH-NG 收 Companion，xcpc 侧用上面的 `export` 同步即可。
- 编译参数建议对齐，否则两边对同一份代码的判定可能不同：
  CPH-NG 现在配的是 `-std=c++17 ... -fsanitize=undefined -ftrapv -march=native`，
  xcpc 默认 `-std=c++20`。要么把 `cph-ng.languages.cppCompilerArgs` 改成
  `-O2 -std=c++20 -DLOCAL`，要么在 xcpc 侧固定 `--std c++17`。
- `xcpc env setup --editor all` 已生成本仓库的 `.vscode/tasks.json`、`.vscode/settings.json`、
  `.clangd` 与 `compile_flags.txt`；任务面板里的 **XCPC: Run samples** 以当前打开文件运行，
  和 CPH-NG 面板指向同一个文件。

## 注意

- cron 用的是系统时区（当前为 Asia/Shanghai），所以提交日期和本机日期一致。
- 推送需要凭据。若远端是私有仓库且没配凭据，push 会失败并记录警告，本地提交不受影响；
  可以配置 `git config credential.helper store` 或改用 SSH 地址。
