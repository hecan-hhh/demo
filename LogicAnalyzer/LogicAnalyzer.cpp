#include "LogicAnalyzer.h"
#include <QtSerialPort/qserialportinfo.h>
#include <QtSerialPort/qserialport.h>
#include <qdebug.h>
#include <qmessagebox.h>
#include <QTextBlock>      // 添加 QTextBlock 头文件
#include <QTextDocument>   // 添加 QTextDocument 头文件
#include <QTextCursor>     // 添加 QTextCursor 头文件
#include <QTextCodec>      // 添加 QTextCodec 头文件 - 重要！用于编码转换

LogicAnalyzer::LogicAnalyzer(QWidget* parent)
    : QWidget(parent)
    , serialPort(nullptr)
    , isPortOpen(false)
    , refreshTimer(nullptr)
{
    ui.setupUi(this);
    // 初始化串口对象
    serialPort = new QSerialPort(this);

    // 初始化定时器
    refreshTimer = new QTimer(this);
    refreshTimer->setInterval(3000);  // 3秒刷新一次

    // 连接信号和槽
    connect(ui.OpenSerialButton, &QPushButton::clicked, this, &LogicAnalyzer::onOpenPortClicked);
    connect(ui.ClearRButton, &QPushButton::clicked, this, &LogicAnalyzer::onClearRButtonClicked);
    connect(refreshTimer, &QTimer::timeout, this, &LogicAnalyzer::scanSerialPorts);
    connect(serialPort, &QSerialPort::readyRead, this, &LogicAnalyzer::onSerialDataReceived);
    // 添加清除发送
    connect(ui.ClearSButton, &QPushButton::clicked, this, &LogicAnalyzer::onClearSButtonClicked);
    connect(ui.SendButton, &QPushButton::clicked, this, &LogicAnalyzer::onSendButtonClicked);
    connect(refreshTimer, &QTimer::timeout, this, &LogicAnalyzer::scanSerialPorts);
    connect(serialPort, &QSerialPort::readyRead, this, &LogicAnalyzer::onSerialDataReceived);

    scanSerialPorts();
    // 启动定时刷新
    refreshTimer->start();
}

LogicAnalyzer::~LogicAnalyzer()
{
    if (serialPort->isOpen()) {
        serialPort->close();
    }
    delete serialPort;
}

// 扫描可用的串口
void LogicAnalyzer::scanSerialPorts()
{
    // 如果串口已打开，不刷新列表
    if (isPortOpen) {
        return;
    }

    // 保存当前选择的串口
    QString currentPort = ui.SerialSelect->currentText();

    // 清空下拉框
    ui.SerialSelect->clear();

    // 获取所有可用串口
    QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();

    if (ports.isEmpty()) {
        // 没有可用串口
        ui.SerialSelect->addItem("no Serial");
        ui.SerialSelect->setEnabled(false);

        // 如果界面有打开按钮，禁用它
        if (ui.OpenSerialButton) {
            ui.OpenSerialButton->setEnabled(false);
        }
    }
    else {
        // 有可用串口
        ui.SerialSelect->setEnabled(true);

        if (ui.OpenSerialButton) {
            ui.OpenSerialButton->setEnabled(true);
        }

        // 添加所有可用串口到下拉框
        for (const QSerialPortInfo& portInfo : ports) {
            // 可以显示更多信息
            QString displayText = QString("%1 - %2")
                .arg(portInfo.portName())
                .arg(portInfo.description());

            // 或者只显示端口名
            // QString displayText = portInfo.portName();

            ui.SerialSelect->addItem(displayText);

            // 可以保存完整信息到 item data
            // ui.comboBox->addItem(displayText, portInfo.portName());
        }

        // 尝试恢复之前的选择
        int index = ui.SerialSelect->findText(currentPort);
        if (index >= 0) {
            ui.SerialSelect->setCurrentIndex(index);
        }
        else if (ui.SerialSelect->count() > 0) {
            // 默认选择第一个
            ui.SerialSelect->setCurrentIndex(0);
        }
    }
}

// 清除接收框内容
void LogicAnalyzer::onClearRButtonClicked()
{
    qDebug() << u8"点击清除接收框按钮";

    // 清除接收文本框内容
    ui.plainTextEdit_R->clear();

    // 可选：添加状态提示
    qDebug() << u8"接收框已清空";

    // 可选：如果界面有状态栏，可以显示提示信息
    // statusBar()->showMessage(u8"接收框已清空", 2000);
}

// 打开/关闭串口
// 实现打开/关闭串口函数
void LogicAnalyzer::onOpenPortClicked()
{
    qDebug() << u8"点击打开/关闭串口按钮";

    if (!isPortOpen) {
        // 打开串口
        QString selectedText = ui.SerialSelect->currentText();

        qDebug() << u8"尝试打开串口:" << selectedText;

        // 检查是否真的有串口
        if (selectedText == u8"无可用串口" || selectedText.isEmpty()) {
            QMessageBox::warning(this, u8"警告", u8"没有可用的串口！");
            scanSerialPorts();  // 重新扫描
            return;
        }

        // 提取端口名
        QString portName = selectedText.split(" - ").first().trimmed();

        qDebug() << u8"实际端口名:" << portName;

        // 获取选择的波特率
        QString bpsText = ui.BpsSelect->currentText();
        qint32 baudRate = QSerialPort::Baud9600;  // 默认9600

        if (bpsText == "115200") {
            baudRate = QSerialPort::Baud115200;
        }
        else if (bpsText == "9600") {
            baudRate = QSerialPort::Baud9600;
        }

        qDebug() << u8"波特率:" << bpsText;

        // 设置串口参数
        serialPort->setPortName(portName);
        serialPort->setBaudRate(baudRate);
        serialPort->setDataBits(QSerialPort::Data8);
        serialPort->setParity(QSerialPort::NoParity);
        serialPort->setStopBits(QSerialPort::OneStop);
        serialPort->setFlowControl(QSerialPort::NoFlowControl);

        // 尝试打开串口
        if (serialPort->open(QIODevice::ReadWrite)) {
            isPortOpen = true;
            qDebug() << u8"串口打开成功";

            // 更新按钮文本（假设按钮名称为 openButton）
            ui.OpenSerialButton->setText(u8"关闭串口");

            // 禁用串口选择下拉框和波特率选择
            ui.SendButton->setEnabled(false);
            ui.BpsSelect->setEnabled(false);

            // 启用发送按钮
            ui.SendButton->setEnabled(true);

            // 停止自动刷新
            refreshTimer->stop();

            // 连接数据接收信号
            connect(serialPort, &QSerialPort::readyRead, this, &LogicAnalyzer::onSerialDataReceived);

            qDebug() << u8"串口打开成功：" << portName << u8"波特率：" << bpsText;
        }
        else {
            qDebug() << u8"串口打开失败:" << serialPort->errorString();
            QMessageBox::critical(this, u8"错误",
                QString(u8"无法打开串口 %1\n错误：%2")
                .arg(portName)
                .arg(serialPort->errorString()));
        }
    }
    else {
        // 关闭串口
        qDebug() << u8"关闭串口";

        // 断开数据接收信号
        disconnect(serialPort, &QSerialPort::readyRead, this, &LogicAnalyzer::onSerialDataReceived);

        serialPort->close();
        isPortOpen = false;

        // 更新按钮文本
        ui.OpenSerialButton->setText(u8"打开串口");

        // 启用串口选择下拉框和波特率选择
        ui.SerialSelect->setEnabled(true);
        ui.BpsSelect->setEnabled(true);

        // 禁用发送按钮
        ui.SendButton->setEnabled(false);

        // 重新启动自动刷新
        refreshTimer->start();

        qDebug() << u8"串口已关闭";
    }
}
/**********************接收数据*******************************/
// 修改接收函数
void LogicAnalyzer::onSerialDataReceived()
{
    if (serialPort && serialPort->isOpen()) {
        QByteArray data = serialPort->readAll();
        
        if (!data.isEmpty()) {
            // 调试输出原始数据
            qDebug() << u8"接收到数据，长度:" << data.size();
            qDebug() << u8"HEX:" << data.toHex(' ').toUpper();
            
            // 判断数据格式
            if (isIdResponse(data)) {
                // 处理ID响应 "1ALS"
                processIdResponse(data);
            }
            else if (isMetadataResponse(data)) {
                // 处理元数据
                processMetadataWithState(data);
            }
            else {
                // 其他数据（如采样数据）
                processOtherData(data);
            }
        }
    }
}
/***********************************************************/
// 判断是否是ID响应
bool LogicAnalyzer::isIdResponse(const QByteArray& data)
{
    // 检查是否是4字节的"1ALS"
    if (data.size() == 4) {
        return (data[0] == '1' && data[1] == 'A' && 
                data[2] == 'L' && data[3] == 'S');
    }
    return false;
}

// 处理ID响应
void LogicAnalyzer::processIdResponse(const QByteArray& data)
{
    QString displayText = QString(u8"[设备ID] %1").arg(QString::fromLatin1(data));
    ui.plainTextEdit_R->appendPlainText(displayText);
    qDebug() << displayText;
}

// 判断是否是元数据响应
bool LogicAnalyzer::isMetadataResponse(const QByteArray& data)
{
    if (data.isEmpty()) return false;
    
    // 检查第一个字节是否是已知的元数据token
    uint8_t firstByte = static_cast<uint8_t>(data[0]);
    
    // 根据下位机代码，可能的token有：0x01, 0x21, 0x22, 0x23, 0x40, 0x41
    static const uint8_t metadataTokens[] = {0x01, 0x21, 0x22, 0x23, 0x40, 0x41};
    
    for (uint8_t token : metadataTokens) {
        if (firstByte == token) {
            return true;
        }
    }
    return false;
}

// 使用状态机处理元数据
void LogicAnalyzer::processMetadataWithState(const QByteArray& data)
{
    // 逐个字节处理
    for (int i = 0; i < data.size(); i++) {
        uint8_t byte = static_cast<uint8_t>(data[i]);
        processMetadataByte(byte);
    }
}

// 状态机解析元数据字节
void LogicAnalyzer::processMetadataByte(uint8_t byte)
{
    static enum ParseState {
        STATE_IDLE,          // 空闲状态，等待key
        STATE_STRING_DATA,   // 读取字符串数据
        STATE_LONG_DATA,     // 读取32位数据
        STATE_SHORT_DATA     // 读取8位数据
    } state = STATE_IDLE;
    
    static uint8_t currentKey;
    static uint8_t currentType;
    static int bytesRemaining;
    static QByteArray dataBuffer;
    static QString stringBuffer;
    
    switch (state) {
        case STATE_IDLE:
            // 等待key
            if (byte == 0x00) {
                // 结束标志
                ui.plainTextEdit_R->appendPlainText(u8"[元数据结束]");
                qDebug() << u8"元数据结束";
                return;
            }
            
            currentKey = byte;
            currentType = byte >> 5;  // 右移5位
            
            qDebug() << QString(u8"读取key: 0x%1, type=%2")
                        .arg(currentKey, 2, 16, QChar('0')).toUpper()
                        .arg(currentType);
            
            if (currentType == 0) {
                // 字符串类型
                state = STATE_STRING_DATA;
                stringBuffer.clear();
                qDebug() << u8"开始读取字符串";
            }
            else if (currentType == 1) {
                // 32位长整型
                state = STATE_LONG_DATA;
                bytesRemaining = 4;
                dataBuffer.clear();
                qDebug() << u8"开始读取32位数据";
            }
            else if (currentType == 2) {
                // 8位短整型
                state = STATE_SHORT_DATA;
                bytesRemaining = 1;
                dataBuffer.clear();
                qDebug() << u8"开始读取8位数据";
            }
            else {
                // 未知类型，保持IDLE状态
                qDebug() << u8"未知type，跳过";
            }
            break;
            
        case STATE_STRING_DATA:
            // 读取字符串数据，直到遇到0x00
            if (byte == 0x00) {
                // 字符串结束
                QString displayText;
                QString tokenName = getTokenName(currentKey);
                
                if (!tokenName.isEmpty()) {
                    displayText = QString(u8"[%1] %2").arg(tokenName).arg(stringBuffer);
                }
                else {
                    displayText = QString(u8"[key=0x%1] 字符串: %2")
                        .arg(currentKey, 2, 16, QChar('0')).toUpper()
                        .arg(stringBuffer);
                }
                
                ui.plainTextEdit_R->appendPlainText(displayText);
                qDebug() << displayText;
                
                // 回到IDLE状态，准备读取下一个key
                state = STATE_IDLE;
            }
            else {
                // 累积字符串字符
                stringBuffer.append(QChar(byte));
            }
            break;
            
        case STATE_LONG_DATA:
            // 读取32位数据
            dataBuffer.append(static_cast<char>(byte));
            bytesRemaining--;
            
            if (bytesRemaining <= 0) {
                // 读取完成，解析32位整数
                if (dataBuffer.size() >= 4) {
                    // 小端序解析
                    uint32_t value = 
                        (static_cast<uint8_t>(dataBuffer[3])) |
                        (static_cast<uint8_t>(dataBuffer[2]) << 8) |
                        (static_cast<uint8_t>(dataBuffer[1]) << 16) |
                        (static_cast<uint8_t>(dataBuffer[0]) << 24);
                    
                    QString displayText;
                    QString tokenName = getTokenName(currentKey);
                    
                    if (!tokenName.isEmpty()) {
                        // 根据不同的token格式化输出
                        if (currentKey == 0x21) { // SAMPLE MEM
                            displayText = QString(u8"[%1] %2 字节")
                                .arg(tokenName).arg(value);
                        }
                        else if (currentKey == 0x23) { // SAMPLE RATE
                            QString rateStr;
                            if (value >= 1000000) {
                                rateStr = QString("%1 MHz").arg(value / 1000000.0, 0, 'f', 2);
                            }
                            else if (value >= 1000) {
                                rateStr = QString("%1 kHz").arg(value / 1000.0, 0, 'f', 2);
                            }
                            else {
                                rateStr = QString("%1 Hz").arg(value);
                            }
                            displayText = QString(u8"[%1] %2").arg(tokenName).arg(rateStr);
                        }
                        else {
                            displayText = QString(u8"[%1] %2").arg(tokenName).arg(value);
                        }
                    }
                    else {
                        displayText = QString(u8"[key=0x%1] 32位整数: %2 (0x%3)")
                            .arg(currentKey, 2, 16, QChar('0')).toUpper()
                            .arg(value)
                            .arg(value, 8, 16, QChar('0')).toUpper();
                    }
                    
                    ui.plainTextEdit_R->appendPlainText(displayText);
                    qDebug() << displayText;
                }
                
                // 回到IDLE状态
                state = STATE_IDLE;
            }
            break;
            
        case STATE_SHORT_DATA:
            // 读取8位数据
            uint8_t value = byte;
            
            QString displayText;
            QString tokenName = getTokenName(currentKey);
            
            if (!tokenName.isEmpty()) {
                displayText = QString(u8"[%1] %2").arg(tokenName).arg(value);
            }
            else {
                displayText = QString(u8"[key=0x%1] 8位整数: %2 (0x%3)")
                    .arg(currentKey, 2, 16, QChar('0')).toUpper()
                    .arg(value)
                    .arg(value, 2, 16, QChar('0')).toUpper();
            }
            
            ui.plainTextEdit_R->appendPlainText(displayText);
            qDebug() << displayText;
            
            // 回到IDLE状态
            state = STATE_IDLE;
            break;
    }
}

// 获取token的名称
QString LogicAnalyzer::getTokenName(uint8_t token)
{
    switch (token) {
        case 0x01: return u8"设备名称";
        case 0x21: return u8"采样内存";
        case 0x22: return u8"动态内存";
        case 0x23: return u8"最大采样率";
        case 0x40: return u8"探针数量";
        case 0x41: return u8"协议版本";
        default: return QString();
    }
}

// 处理其他数据（如采样数据）
void LogicAnalyzer::processOtherData(const QByteArray& data)
{
    // 可能是采样数据或其他数据
    if (data.size() > 50) {
        // 大量数据，可能是采样数据
        ui.plainTextEdit_R->appendPlainText(
            QString(u8"[采样数据] 长度: %1 字节").arg(data.size()));
        qDebug() << u8"接收到采样数据，长度:" << data.size();
        
        // 可选：显示前几个字节用于调试
        if (data.size() > 0) {
            QString samplePreview;
            int previewCount = qMin(20, data.size());
            for (int i = 0; i < previewCount; i++) {
                samplePreview += QString("%1 ").arg(
                    static_cast<uint8_t>(data[i]), 2, 16, QChar('0')).toUpper();
            }
            if (data.size() > previewCount) {
                samplePreview += "...";
            }
            
            qDebug() << u8"数据预览:" << samplePreview;
        }
    }
    else {
        // 小数据量，可能是其他命令响应
        ui.plainTextEdit_R->appendPlainText(
            QString(u8"[未知数据] 长度: %1 字节").arg(data.size()));
        
        // 显示为十六进制
        QString hexData;
        for (int i = 0; i < data.size(); i++) {
            hexData += QString("%1 ").arg(
                static_cast<uint8_t>(data[i]), 2, 16, QChar('0')).toUpper();
        }
        ui.plainTextEdit_R->appendPlainText(u8"HEX: " + hexData);
    }
}


void LogicAnalyzer::onSendButtonClicked()
{
    qDebug() << u8"点击发送按钮";

    // 检查串口是否已打开
    if (!serialPort || !serialPort->isOpen()) {
        QMessageBox::warning(this, u8"警告", u8"请先打开串口！");
        return;
    }

    // 获取发送框中的文本
    QString sendText = ui.textEdit_S->toPlainText();

    if (sendText.isEmpty()) {
        QMessageBox::warning(this, u8"警告", u8"发送内容不能为空！");
        return;
    }

    qDebug() << u8"待发送文本：" << sendText;

    // 根据选择的编码格式发送数据
    if (ui.EncodingSelect) {
        QString encoding = ui.EncodingSelect->currentText();

        if (encoding == "ASCII") {
            // ASCII 模式
            sendAsciiData(sendText);
        }
        else if (encoding == "HEX") {
            // HEX 模式
            sendHexData(sendText);
        }
        else if (encoding == "GBK") {
            // GBK 模式
            sendGBKData(sendText);
        }
        else {
            // 默认使用ASCII模式
            sendAsciiData(sendText);
        }
    }
    else {
        // 如果没有编码选择控件，使用智能判断
        bool isHex = false;

        // 检查是否为纯十六进制（0-9, A-F, a-f, 空格）
        QString cleanText = sendText;
        cleanText.remove(QRegExp("\\s"));
        QRegExp hexRegExp("^[0-9A-Fa-f]*$");
        if (hexRegExp.exactMatch(cleanText) && cleanText.length() % 2 == 0) {
            // 看起来像十六进制
            int reply = QMessageBox::question(this, u8"确认",
                u8"检测到类似十六进制数据，是否以HEX格式发送？",
                QMessageBox::Yes | QMessageBox::No);

            if (reply == QMessageBox::Yes) {
                sendHexData(sendText);
                return;
            }
        }

        // 默认发送ASCII/GBK
        sendAsciiData(sendText);
    }
}


// 发送十六进制数据（改进版）
void LogicAnalyzer::sendHexData(const QString& text)
{
    qDebug() << u8"发送HEX数据：" << text;

    // 支持多种格式的十六进制输入：
    // 1. "01 02 03 04"    // 空格分隔
    // 2. "01,02,03,04"    // 逗号分隔
    // 3. "01-02-03-04"    // 减号分隔
    // 4. "01020304"       // 连续
    // 5. "0x01,0x02"      // 带0x前缀
    // 6. "0x01 0x02"      // 带0x前缀和空格

    QString cleanText = text;

    // 移除常见的分隔符和前缀
    cleanText = cleanText.toUpper();  // 转换为大写，方便处理
    cleanText.remove(QRegExp("0X"));  // 移除0x前缀
    cleanText.remove(QRegExp("\\\\x")); // 移除\x前缀
    cleanText.remove(QRegExp("[\\s,;:\\-]")); // 移除空格、逗号、分号、冒号、减号等分隔符

    // 检查是否为有效的十六进制字符串
    QRegExp hexRegExp("^[0-9A-F]*$");
    if (!hexRegExp.exactMatch(cleanText)) {
        // 显示具体哪个字符无效
        for (int i = 0; i < cleanText.length(); i++) {
            QChar ch = cleanText[i];
            if (!((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'F'))) {
                QMessageBox::warning(this, u8"警告",
                    QString(u8"包含非十六进制字符：'%1' (位置：%2)")
                    .arg(ch)
                    .arg(i + 1));
                return;
            }
        }
        QMessageBox::warning(this, u8"警告", u8"包含非十六进制字符！");
        return;
    }

    // 检查长度是否为偶数
    if (cleanText.length() % 2 != 0) {
        int reply = QMessageBox::question(this, u8"确认",
            u8"十六进制数据长度不是偶数，是否在前面补0？\n原始数据: " + cleanText,
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            cleanText = "0" + cleanText;  // 在前面补0
        }
        else {
            QMessageBox::warning(this, u8"警告", u8"十六进制数据长度必须为偶数！");
            return;
        }
    }

    // 转换为字节数组
    QByteArray data;
    bool ok;
    for (int i = 0; i < cleanText.length(); i += 2) {
        QString byteStr = cleanText.mid(i, 2);
        uint8_t byte = byteStr.toUShort(&ok, 16);
        if (!ok) {
            QMessageBox::warning(this, u8"警告", QString(u8"无效的十六进制字节：%1").arg(byteStr));
            return;
        }
        data.append(static_cast<char>(byte));
    }

    qDebug() << u8"HEX转换后的字节(HEX):" << data.toHex(' ').toUpper();

    // 发送数据
    qint64 bytesWritten = serialPort->write(data);

    if (bytesWritten == -1) {
        QMessageBox::critical(this, u8"错误", u8"发送失败：" + serialPort->errorString());
    }
    else {
        qDebug() << u8"HEX数据发送成功，字节数：" << bytesWritten;

        // 显示发送的数据（格式化显示）
        QString displayText;
        for (int i = 0; i < data.size(); i++) {
            displayText += QString("%1 ").arg(static_cast<unsigned char>(data[i]), 2, 16, QChar('0')).toUpper();
        }
       // ui.plainTextEdit_R->appendPlainText("[发送HEX] " + displayText.trimmed());
    }
}
// 发送数据 - 明确使用GBK编码
void LogicAnalyzer::sendAsciiData(const QString& text)
{
    qDebug() << u8"发送ASCII数据：" << text;

    // 明确使用GBK编码
    QTextCodec* gbkCodec = QTextCodec::codecForName("GBK");
    QByteArray data;

    if (gbkCodec) {
        data = gbkCodec->fromUnicode(text);
        qDebug() << u8"使用GBK编码发送";
    }
    else {
        data = text.toLocal8Bit();
        qDebug() << u8"使用本地编码发送";
    }

    // 调试：显示实际发送的字节
    qDebug() << u8"发送字节(HEX):" << data.toHex(' ').toUpper();

    // 发送数据
    qint64 bytesWritten = serialPort->write(data);

    if (bytesWritten == -1) {
        QMessageBox::critical(this, u8"错误", u8"发送失败：" + serialPort->errorString());
    }
    else {
        qDebug() << u8"发送成功，字节数：" << bytesWritten;

        // 显示发送的数据
       // ui.plainTextEdit_R->appendPlainText("[发送] " + text);
    }
}

// 发送GBK编码数据 
void LogicAnalyzer::sendGBKData(const QString& text)
{
    qDebug() << u8"发送数据：" << text;

    // 明确使用GBK编码
    QTextCodec* gbkCodec = QTextCodec::codecForName("GBK");
    QByteArray data;

    if (gbkCodec) {
        data = gbkCodec->fromUnicode(text);
        qDebug() << u8"使用GBK编码发送";
    }
    else {
        data = text.toLocal8Bit();
        qDebug() << u8"使用本地编码发送";
    }

    // 调试：显示实际发送的字节
    qDebug() << u8"发送字节(HEX):" << data.toHex(' ').toUpper();

    // 发送数据
    qint64 bytesWritten = serialPort->write(data);

    if (bytesWritten == -1) {
        QMessageBox::critical(this, u8"错误", u8"发送失败：" + serialPort->errorString());
    }
    else {
        qDebug() << u8"发送成功，字节数：" << bytesWritten;

        // 显示发送的数据
       // ui.plainTextEdit_R->appendPlainText("[发送] " + text);
    }
}
// 清除发送框内容
void LogicAnalyzer::onClearSButtonClicked()
{
    qDebug() << u8"点击清除发送框按钮";

    // 清除发送文本框内容
    ui.textEdit_S->clear();

    // 可选：添加状态提示
    qDebug() << u8"发送框已清空";
}




// 如果需要手动刷新按钮的功能
void LogicAnalyzer::onRefreshClicked()
{
    scanSerialPorts();
}