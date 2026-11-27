# AUTOTEST
本项目测试case执行方式

DUT配置信息：Config/Device.yaml

项目根目录下终端执行pytest '@tests_to_run.txt'(linux下执行需前面添加python -m),可选参数如下：
--aer-access-check=True/False          是否执行aer准入检查，默认值为True
--uart-aer-check=True/False            是否执行uart aer检查，默认值为True

tests_to_run.txt文件用来配置执行测试用例的范围，内容示例如下：
tests/test_file.py                                 测试py文件下所有测试用例
tests/test_file.py::test_func1                     测试py文件下的test_func1测试用例
tests/test_file.py::TestClass                      测试py文件下的TestClass测试类下的所有测试用例
-m slow                                            执行标记为slow的测试用例
-m interaction                                     执行标记为interaction的测试用例，即交互式半自动化用例
tests/                                             测试目录下的所有测试用例

循环执行测试脚本
例子：执行 10 次
for ($i = 1; $i -le 10; $i++) {
    Write-Host "第 $i 次执行"
    pytest '@tests_to_run.txt'
}
生成aller报告（为避免之前测试数据影响，需在执行测试用例前删除无关的之前生成的aller文件夹，再生成报告）
终端执行：allure serve allure-results

## Environment setup

### Windows (PowerShell)

From project root run:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\setup.ps1
```

Optional parameters:

```powershell
.\setup.ps1 -SkipPythonInstall
.\setup.ps1 -ForceRecreateVenv
.\setup.ps1 -DryRun
```

After setup:

```powershell
.\.venv\Scripts\Activate.ps1
pytest '@tests_to_run.txt'
```

### Linux (Bash)

From project root run:

```bash
chmod +x ./setup.sh
./setup.sh
```

Optional parameters:

```bash
./setup.sh --skip-python-install
./setup.sh --force-recreate-venv
./setup.sh --dry-run
```

After setup:

```bash
source .venv/bin/activate
pytest '@tests_to_run.txt'
```

## 导出功耗日志到 Excel

安装依赖后，执行以下命令可将 `.log` 文件中的每个完整 `power_read` 数据段导出为 Excel；生成的行会按 `total_power` 从小到大排序：

```powershell
python .\Tools\log_power_to_excel.py .\input.log -o .\power_readings.xlsx
```

输出列依次为：`temp`、`VDD(V)`、`VDDA(V)`、`VDDA125(V)`、`VDD18(V)`、`VDDA18(V)`、`IDD(A)`、`IDDA(A)`、`IDDA125(A)`、`IDD18(A)`、`IDDA18(A)`、`Power(W)`。其中 `CH3` 的电压和电流分别写入 `VDDA125(V)` 与 `IDDA125(A)`。
