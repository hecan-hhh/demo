#pragma once

#include <QtWidgets/QWidget>
#include <QtSerialPort/qserialportinfo.h>  // 添加串口信息头文件
#include <QTimer>           // 添加定时器头文件
#include "ui_LogicAnalyzer.h"

class LogicAnalyzer : public QWidget
{
    Q_OBJECT

public:
    LogicAnalyzer(QWidget* parent = nullptr);
    ~LogicAnalyzer();

private slots:
    void scanSerialPorts();                // 扫描串口
    void onOpenPortClicked();              // 打开/关闭串口
    void onSerialDataReceived();           // 接收串口数据
    void onRefreshClicked();               // 刷新串口列表
    void onClearRButtonClicked();
    void onClearSButtonClicked();
    void onSendButtonClicked();

private:
    Ui::LogicAnalyzerClass ui;
    QSerialPort* serialPort;               // 串口对象
    bool isPortOpen;                       // 串口状态标志
    QTimer* refreshTimer;                  // 自动刷新定时器

    // 新增的发送函数
    void sendAsciiData(const QString& text);
    void sendGBKData(const QString& text);
    void sendHexData(const QString& text);

    // ================== 新增的解析相关成员 ==================

    // 解析状态枚举
    enum ParseState {
        STATE_IDLE,          // 空闲状态，等待key
        STATE_STRING_DATA,   // 读取字符串数据
        STATE_LONG_DATA,     // 读取32位数据
        STATE_SHORT_DATA     // 读取8位数据
    };

    // 解析相关成员变量
    ParseState parseState;         // 当前解析状态
    uint8_t currentKey;            // 当前解析的key
    uint8_t currentType;           // key右移5位的结果
    int bytesRemaining;            // 需要读取的剩余字节数
    QByteArray dataBuffer;         // 数据缓冲区（用于存储非字符串数据）
    QString stringBuffer;          // 字符串缓冲区

    // 解析相关的辅助函数
    void processIdResponse(const QByteArray& data);        // 处理ID响应
    void processMetadataWithState(const QByteArray& data); // 处理元数据
    void processMetadataByte(uint8_t byte);                // 处理单个元数据字节
    void processOtherData(const QByteArray& data);         // 处理其他数据

    // 判断函数
    bool isIdResponse(const QByteArray& data);             // 判断是否是ID响应
    bool isMetadataResponse(const QByteArray& data);       // 判断是否是元数据响应

    // 工具函数
    QString getTokenName(uint8_t token);                   // 获取token名称
    void resetParseState();                                // 重置解析状态

    // ================== 新增的命令发送函数 ==================
    void sendSimpleCommand(uint8_t cmd);                   // 发送简单命令
    void onClearStateClicked();                           // 清除解析状态
    void onSendSimpleCommand();                           // 发送简单命令（用于按钮）
};