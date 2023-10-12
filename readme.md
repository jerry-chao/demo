
## 基础知识

BrokerID统一为:9999，默认的APPID为simnow_client_test，认证码为0000000000000000（16个0），默认开启终端认证，程序化用户可以选择不开终端认证接入。

```
服务1
FrontAddr=tcp://180.168.146.187:10201
FrontMdAddr=tcp://180.168.146.187:10211

服务2
FrontAddr=tcp://180.168.146.187:10130
FrontMdAddr=tcp://180.168.146.187:10131
```
## 登录

1. 完成基础登录
2. 下单

## 流程过程

1. 下单超过0.1的卖出
2. 下单低于0.1的买入


## 服务地址

```
联通一：140.206.241.65
联通二：140.206.241.64
电信一：101.226.250.226
电信二：101.226.250.225
内网一：172.219.9.101
内网二：172.219.9.102
交易端口：51205
行情端口：51213
brokerid：7080
```

### 安装步骤

#### 安装spdlog相关的模块

```
$ git clone https://github.com/gabime/spdlog.git
$ cd spdlog && mkdir build && cd build
$ cmake .. && make -j
$ sudo make install
```

## 概念介绍

///开仓
#define THOST_FTDC_OF_Open '0'
///平仓
#define THOST_FTDC_OF_Close '1'
///强平
#define THOST_FTDC_OF_ForceClose '2'
///平今
#define THOST_FTDC_OF_CloseToday '3'
///平昨
#define THOST_FTDC_OF_CloseYesterday '4'
///强减
#define THOST_FTDC_OF_ForceOff '5'
///本地强平
#define THOST_FTDC_OF_LocalForceClose '6'


### 买涨
#### 平今失败
THOST_FTDC_D_Sell THOST_FTDC_OF_Close

#### 下单失败重试
THOST_FTDC_D_Sell THOST_FTDC_OF_CloseToday
THOST_FTDC_D_Buy THOST_FTDC_OF_Open

#### 启动初始化

1. 卖
THOST_FTDC_D_Sell THOST_FTDC_OF_CloseToday
2. 买
THOST_FTDC_D_Buy THOST_FTDC_OF_Open

#### 成交
1. 买
THOST_FTDC_D_Buy THOST_FTDC_OF_Open
2. 卖
THOST_FTDC_D_Sell THOST_FTDC_OF_CloseToday


### 空单

#### 平今失败，进行平昨
THOST_FTDC_D_Buy THOST_FTDC_OF_CloseYesterday

#### 下单失败重试
THOST_FTDC_D_Sell THOST_FTDC_OF_Open
THOST_FTDC_D_Buy THOST_FTDC_OF_Close

#### 启动初始化

1. 卖
THOST_FTDC_D_Sell THOST_FTDC_OF_Open
2. 买
THOST_FTDC_D_Buy THOST_FTDC_OF_Close

#### 成交
1. 卖
THOST_FTDC_D_Sell THOST_FTDC_OF_Open
2. 买
THOST_FTDC_D_Buy THOST_FTDC_OF_Close