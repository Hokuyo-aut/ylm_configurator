#include <iostream>

#include "YlmHandler.h"
#include "Data/ScanParameterData.h"
#include "Data/SystemVersionData.h"
#include "Data/AngleRangeData.h"
#include "Data/MaxRangeData.h"
#include "Data/ScanParameterOpt.h"
#include "Data/State.h"
#include "Data/SensorId.h"
#include "Data/PersistentSettings.h"
#include "Data/TimeSyncStatus.h"

#include <boost/json/src.hpp>
#include <boost/beast.hpp>

using namespace YlmConfigurator;

/**
 * @brief スキャンパラメータ読み込み/書込み
 *
 */
void samplePostThenGet();

/**
 * @brief スキャンパラメータの設定可能範囲取得
 *
 */
void sampleGetParamOpt();

/**
 * @brief バージョン情報取得
 *
 */
void sampleSystemVersion();

/**
 * @brief センサ状態取得
 *
 */
void sampleState();

/**
 * @brief スキャン開始
 *
 */
void sampleStartScan();

/**
 * @brief スキャン停止
 *
 */
void sampleStopScan();

/**
 * @brief メッセージ取得
 *
 */
void sampleMessages();

/**
 * @brief センサID取得
 *
 */
void sampleGetSensorId();

/**
 * @brief 永続設定の取得
 * 
 */
void samplePersistentSettings();

/**
 * @brief 再起動
 *
 */
void sampleRestart();

/**
 * @brief 電源を落とす
 *
 */
void sampleDisable();

void sampleTimeSyncStatus();

using namespace YlmConfigurator;
using namespace boost::beast::http;
using HttpResponse = boost::beast::http::response<boost::beast::http::string_body>;

std::string host = "192.168.0.10";
Handler handler = Handler();

int main()
{
    handler.setTimeout(2);
    handler.setHost(host);

    samplePostThenGet();
    samplePersistentSettings();
    sampleTimeSyncStatus();
    sampleGetSensorId();
    sampleGetParamOpt();
    sampleSystemVersion();
    sampleState();
    sampleStartScan();
    sampleStopScan();
    sampleMessages();
    sampleDisable();
    sampleRestart();

    return 0;
}

void sampleGetParamOpt()
{
    ScanParameterOpt opt;
    std::string response;

    if (handler.tryGetScanParamOption(response, opt)) {
        std::cout << "SCANPARAM OPT SUCCESS" << std::endl;
    } else {
        std::cout << "SCANPARAM OPT FAILURE" << std::endl;
    }
}

void samplePostThenGet()
{
    ScanParameterData scanParam;
    std::string response;

    std::vector<ScanParameterEntry> entries;
    ScanParameterEntry entry{};
    entry.angleRange.begin = -30;
    entry.angleRange.end = 30;
    entry.angleRange.step = 1.0;
    entry.fpsMultiple = 1;
    entry.frameRate = 900;
    entry.laserPower = 70;
    entry.integratedTime = 15;
    entry.binning = 2;
    entry.snrThreshold = 500;
    entry.nnLevel = 0;
    entry.userTag = 0;
    entry.hdrLaserPower = 100;
    entry.hdrIntegratedTime = 1;
    entries.push_back(entry);

    entry = ScanParameterEntry{};
    entry.angleRange.begin = -25;
    entry.angleRange.end = 25;
    entry.fpsMultiple = 2;
    entry.frameRate = 910;
    entry.laserPower = 70;
    entry.integratedTime = 15;
    entry.binning = 1;
    entry.snrThreshold = 400;
    entry.nnLevel = 1;
    entry.userTag = 1;
    entry.hdrLaserPower = 90;
    entry.hdrIntegratedTime = 2;
    entries.push_back(entry);

    entry = ScanParameterEntry{};
    entry.angleRange.begin = -10;
    entry.angleRange.end = -10;
    entry.angleRange.step = 2;
    entry.fpsMultiple = 3;
    entry.frameRate = 911;
    entry.laserPower = 70;
    entry.integratedTime = 15;
    entry.binning = 4;
    entry.snrThreshold = 300;
    entry.nnLevel = 3;
    entry.userTag = 2;
    entry.hdrLaserPower = 80;
    entry.hdrIntegratedTime = 3;
    entries.push_back(entry);

    scanParam.setMaxRange(MaxRangeData(MaxRangeData::longRangeM));
    scanParam.setDspMode(1);
    scanParam.setInterleave(false);
    scanParam.setHdrThreshold(4000);
    scanParam.setEntries(entries);

    auto postResult = handler.tryPostScanParam(response, scanParam) ? "SUCCESS" : "FAILURE";
    std::cout << "SCANPARAM POST " << postResult << std::endl;
    auto getResult = handler.tryGetScanParam(response, scanParam) ? "SUCCESS" : "FAILURE";
    std::cout << "SCANPARAM GET " << getResult << std::endl;
}

void sampleSystemVersion()
{
    std::string response;
    SystemVersionData version;
    auto output = handler.tryGetSystemVersion(response, version) ? "SUCCESS" : "FAILURE";
    std::cout << "SYSTEMVERSION GET " << output << std::endl;
}

void sampleState()
{
    State state;
    std::string response;
    auto output = handler.tryGetState(response, state) ? "SUCCESS" : "FAILURE";
    std::cout << "STATE GET " << output;
    if (output) {
        std::cout << " " << state.state << std::endl;
    } else {
        std::cout << std::endl;
    }
}

void sampleStartScan()
{
    std::string response;
    auto output = handler.tryStartScan(response) ? "SUCCESS" : "FAILURE";
    std::cout << "STARTSCAN GET " << output << std::endl;
}

void sampleStopScan()
{
    std::string response;
    auto output = handler.tryStopScan(response) ? "SUCCESS" : "FAILURE";
    std::cout << "STOPSCAN GET " << output << std::endl;
}

void sampleMessages()
{
    std::string response;
    handler.tryGetMessages(response);
    std::cout << response << std::endl;
}

void sampleGetSensorId()
{
    SensorId sensorId;
    std::string response;
    auto output = handler.tryGetSensorId(response, sensorId) ? "SUCCESS" : "FAILURE";
    std::cout << "SENSORID GET " << output << std::endl;
    if (output) {
        std::cout << "Sensor ID: " << sensorId.id << std::endl;
    }
}

void samplePersistentSettings()
{
    std::string response;
    PersistentSettings persistentSettings;
    handler.tryGetPersistentSettings(response, persistentSettings);
    std::cout << "Persistent Settings: " << response << std::endl;
}

void sampleRestart()
{
    std::string response;
    handler.tryPostRestart(response);
    std::cout << "Restart : " << response << std::endl;
}

void sampleDisable()
{
    std::string response;
    auto result = handler.tryPostDisable(response) ? "SUCCESS" : "FAILURE";
    std::cout << "Disable : " << result << std::endl;
}

void sampleTimeSyncStatus()
{
    std::string response;
    TimeSyncStatus timeSyncStatus;
    if (handler.tryGetTimeSyncStatus(response, timeSyncStatus)) {
        std::cout << "system_clock_synced: " << timeSyncStatus.systemClockSynced << std::endl;
    } else {
        std::cout << "Failed to get Time Sync Status." << std::endl;
    }
}
