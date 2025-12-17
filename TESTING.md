# 期货程序化交易系统测试指南

## 概述

本文档说明如何运行针对期货程序化交易系统的全面测试套件。测试套件涵盖了《require.txt》中定义的所有必测和选测项目。

## 测试程序列表

1. `test_basic_trading` - 基础交易功能测试
2. `test_abnormal_monitoring` - 异常监测测试
3. `test_threshold_management` - 阈值管理测试
4. `test_error_prevention` - 错误防范测试
5. `test_emergency_handling` - 应急处置测试
6. `test_log_recording` - 日志记录测试

## 运行测试

### 方法一：使用自动化脚本（推荐）

```bash
cd /home/zhangchao/work/demo
./run_all_tests.sh
```

该脚本将：
1. 自动构建所有测试程序
2. 依次运行每个测试程序
3. 在每个测试之间暂停，等待用户按键继续

### 方法二：手动运行单个测试

```bash
cd /home/zhangchao/work/demo/build
make
../bin/test_basic_trading
```

## 测试输出

每个测试程序都会：
1. 在控制台输出测试结果
2. 记录日志到系统日志文件
3. 提示需要截图的位置（用于文档提交）

## 截图要求

根据《require.txt》的要求，在每个测试的关键节点都需要截图：
- 登录成功界面
- 订单提交和回报界面
- 系统状态变化界面
- 错误提示界面
- 日志记录界面

请确保在测试过程中按提示进行截图并保存到指定位置。

## 注意事项

1. 确保系统已正确配置连接参数（config.ini）
2. 确保网络连接正常
3. 确保有足够的权限运行测试
4. 某些测试可能需要真实的交易环境配合