#pragma once
#pragma warning(push, 0)
#include "EuroScopePlugIn.h"
#pragma warning(pop)
#include <algorithm>
#include <atomic>
#include <boost/algorithm/string.hpp>
#include <boost/format.hpp>
#include <chrono>
#include <condition_variable>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <regex>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

#include "json/json.h"
#include "rapidjson/document.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/writer.h"
#include "src/api/IRestClient.h"
#include "src/core/CDMQueue.hpp"
#include "src/models/Constant.hpp"
#include "src/models/Plane.h"
#include "src/models/Rate.h"
#include "src/models/ServerRestricted.h"
#include "src/models/VatsimAtcStatus.h"
#include "src/models/sidInterval.h"
#define CURL_STATICLIB
#include <dbghelp.h>
#include <windows.h>
#include <wininet.h>

#include <ctime>
#include <iomanip>

#include "curl/curl.h"
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "Wininet")

#ifdef _WIN32
#include <direct.h>  // _mkdir
#else
#include <sys/stat.h>  // mkdir
#include <sys/types.h>
#endif

#define MY_PLUGIN_NAME "CDM Plugin"
#define MY_PLUGIN_VERSION "2.33.1b"
#define MY_PLUGIN_DEVELOPER "Roger Puig"
#define MY_PLUGIN_COPYRIGHT "GPL v3"
#define MY_PLUGIN_VIEW_AVISO "Euroscope CDM"

#define PLUGIN_WELCOME_MESSAGE "Thanks for using the CDM Plugin for Euroscope!"

using namespace std;
using namespace boost;
using namespace rapidjson;
using namespace EuroScopePlugIn;

struct DeIceRemoteConfig;

class CDM : public EuroScopePlugIn::CPlugIn {
    VatsimAtcStatus vatsimAtcStatus_;

   public:
    CDM();
    virtual ~CDM();
    // Define OnGetTagItem function
    void OnGetTagItem(CFlightPlan FlightPlan, CRadarTarget RadarTarget, int ItemCode, int TagData, char sItemString[16],
                      int* pColorCode, COLORREF* pRGB, double* pFontSize);

    vector<string> getMasterAirports();
    bool isMasterAirport(const string& airport);
    vector<vector<string>> getServerMasterAirports();
    void fetchRelevantFlights();
    bool isDepartureAtcOffline(const string& airport) const;
    bool setCdmServerStatusFromDialog(std::vector<std::string> flight, string request);
    void sendAtfcmPrivateMessageToPilotCon(std::vector<std::string> flight);
    bool sendAtfcmPrivateMessageToPilot(vector<string> flight);
    void sendCdmMessageToPilot(string callsign);
    bool sendCdmPrivateMessageToPilot(string message);
    vector<string> getCDMAirports();

    string getFilterFlightsText();

    vector<vector<string>> returnRelevantFlights();

    bool getRateFromUrl(string url);

    bool getRate();

    Rate rateForRunway(string airport, string depRwy, string mySid);

    int getHourlyRateForRunway(const string& airport, const string& depRwy);

    void PushToOtherControllers(CFlightPlan fp);

    bool updateFlightRange(CFlightPlan FlightPlan, CRadarTarget RadarTarget);

    bool isFlightWithinControllerRange(const string& callsign);

    void deleteFlightStrips(string callsign);

    string EobtPlusTime(string EOBT, int time);

    string getTaxiTime(double lat, double lon, string origin, string depRwy, int deIceTime, string callsign);

    string GetActualTime();

    string GetDateMonthNow();

    CPosition readPosition(string lat, string lon) {
        CPosition p;

        if (!p.LoadFromStrings(lon.c_str(), lat.c_str())) {
            p.m_Latitude = stod(lat);
            p.m_Longitude = stod(lon);
        }
        return p;
    }

    int inPoly(int nvert, double* vertx, double* verty, double testx, double testy);

    string formatTime(string timeString);

    void RemoveDataFromTfc(string callsign);

    void disconnectTfcs();

    string calculateTime(string timeString, double minsToAdd);

    string calculateLessTime(string timeString, double minsToAdd);

    string GetTimeNow();

    void saveData(vector<Plane> slotSnapshot, vector<string> airportSnapshot);

    int getPlanePosition(string callsign);

    void multithread(void (CDM::*f)());

    // Runs a CDM member function on a detached background thread while keeping
    // this object alive for the duration of the call. Every fire-and-forget
    // thread in this plugin must go through here instead of calling
    // std::thread(...).detach() directly: a bare detached thread that captures
    // `this` can still be executing when EuroScope destroys the plugin object,
    // which is a use-after-free. runDetachedTask() tracks in-flight tasks so the
    // destructor can wait for them to finish before the object goes away.
    template <typename Func, typename... Args>
    void runDetachedTask(Func f, Args... args) {
        {
            std::lock_guard<std::mutex> lock(asyncTasksMutex_);
            if (shuttingDown_) {
                return;
            }
            ++activeAsyncTasks_;
        }

        auto completeTask = [this] {
            std::lock_guard<std::mutex> lock(asyncTasksMutex_);
            if (--activeAsyncTasks_ == 0) {
                asyncTasksCv_.notify_all();
            }
        };

        std::thread worker;
        try {
            worker = std::thread([this, f, completeTask, args...]() mutable {
                try {
                    (this->*f)(args...);
                } catch (...) {
                    // A detached task must not propagate exceptions to the process.
                }
                completeTask();
            });
        } catch (...) {
            completeTask();
            throw;
        }

        try {
            worker.detach();
        } catch (...) {
            if (worker.joinable()) {
                worker.join();
            }
            throw;
        }
    }

    // Stops accepting tasks and waits for all started tasks to finish.
    void waitForDetachedTasks();

    bool patternMatches(const string& pattern, const string& str);

    bool checkIsNumber(string str);

    void setDeice(string remText, CFlightPlan fp, string index);

    string getCidByCallsign(string callsign);

    bool flightHasCtotDisabled(string callsign);

    void getSidIntervalValuesUrl(string url);

    double getSidInterval(string mySid, string listSid, string depAirport, string depRwy, string listDepRwy = "");

    bool isCdmAirport(string airport);

    void getCdmServerRestricted(vector<Plane> slotListTemp);

    void sendWaitingTOBT();

    void sendWaitingCdmSts();

    void sendWaitingCdmData();

    void sendCheckCIDLater();

    void updateCdmDataApi(Plane p);

    void setOBTApi(string callsign, string obt, bool triggeredByUser, bool useEobt);

    string getTaxiTime(string callsign);

    void setCdmSts(string callsign, string cdmSts);

    bool isFligthSusp(string callsign);

    void getCdmServerStatus();

    void getCdmServerOnTime();

    void getCdmServerMasterAirports();

    void getNetworkRates();

    vector<vector<string>> getDepAirportPlanes(string airport);

    void getIffOffBlockTimes();

    void getNetworkTobt();

    vector<vector<string>> getAirportPlanesCdmDataSection(string airport);

    void copyServerSavedData(string airport);

    bool addMasterAirport(string icao);

    bool clearMasterAirport(string icao);

    void getCdmServerRelevantFlights();

    void toggleReaMsg(CFlightPlan fp, bool deleteIfExist);

    void addTimeToList(int timeToAdd, string minTSAT);

    void addTimeToListForSpecificAirportAndRunway(int timeToAdd, string minTSAT, string airport, string runway);

    vector<Plane> recalculateSlotList(vector<Plane> mySlotList);

    vector<Plane> cleanUpSlotListVector(vector<Plane> mySlotList);

    void removeLog();

    int GetVersion();

    void createJsonVDGS(vector<Plane> slotListValue, string fileName, string airport);

    bool isNumber(string s);

    bool isEvSlot(string callsign);

    void uploadSftp(string fileName, string airport, string type);

    void upload(string fileName, string airport, string type);

    void uploadFtp(string fileName, string airport, string type);

    void addLogLine(string text);

    vector<string> explode(std::string const& s, char delim);

    bool getTaxiZonesFromUrl(string url);

    bool getCtotsFromUrl(string url);

    // Non-CDM airport EXOT taxi time support
    bool hasNonCdmTaxiZones(string airport);

    int getNonCdmTaxiTime(string airport);

    int getNonCdmTaxiTime(string airport, string runway);

    int getNonCdmTaxiTimeWithPolygonMatch(string airport, string runway, double flightLat, double flightLon);

    void processNonCdmExotFlights();

    bool sendNonCdmExotMessage(string callsign, string airport, int taxiTimeMinutes);

    int GetdifferenceTime(string hour1, string min1, string hour2, string min2);

    int GetDifferenceTimeHHMMSS(const std::string& time1, const std::string& time2, bool negativeValues);

    template <typename Out>
    void split(const string& s, char delim, Out result) {
        istringstream iss(s);
        string item;
        while (getline(iss, item, delim)) {
            *result++ = item;
        }
    }

    vector<string> split(const string& s, char delim) {
        vector<string> elems;
        split(s, delim, back_inserter(elems));
        return elems;
    }

    string destArrayContains(const Value& a, string s) {
        for (SizeType i = 0; i < a.Size(); i++) {
            string test = a[i].GetString();
            SizeType x = static_cast<rapidjson::SizeType>(s.rfind(test, 0));
            if (s.rfind(a[i].GetString(), 0) != -1) return a[i].GetString();
        }
        return "";
    }

    bool arrayContains(const Value& a, string s) {
        for (SizeType i = 0; i < a.Size(); i++) {
            if (a[i].GetString() == s) return true;
        }
        return false;
    }

    bool arrayContains(const Value& a, char s) {
        for (SizeType i = 0; i < a.Size(); i++) {
            if (a[i].GetString()[0] == s) return true;
        }
        return false;
    }

    string arrayToString(const Value& a, char delimiter) {
        string s;
        for (SizeType i = 0; i < a.Size(); i++) {
            s += a[i].GetString()[0];
            if (i != a.Size() - 1) s += delimiter;
        }
        return s;
    }
    bool routeContains(string s, const Value& a) {
        for (SizeType i = 0; i < a.Size(); i++) {
            bool dd = contains(s, a[i].GetString());
            if (contains(s, a[i].GetString())) return true;
        }
        return false;
    }

    void OnFlightPlanDisconnect(CFlightPlan FlightPlan);

    void debugMessage(string type, string message);

    void sendMessage(string type, string message);

    void sendMessage(string message);

    void OnFlightPlanFlightPlanDataUpdate(CFlightPlan FlightPlan);

    void RemoveMasterAirports();

    vector<Plane> backgroundProcess_recaulculate();

    int ToMinutes(const std::string& hhmm);

    Plane refreshTimes(Plane plane, vector<Plane> planes, CFlightPlan FlightPlan, string callsign, string EOBT,
                       string TSATfinal, string TTOTFinal, string origin, int taxiTime, string depRwy, Rate dataRate,
                       bool aircraftFind, bool aicraftInFinalTimesList);

    string getCorrectTTOT(string TTOTInitial, bool hasManualCtot, const vector<Plane>& planes, int rateHour,
                          const string& callsign, const string& origin, const string& depRwy, const string& timeNow,
                          double taxiTime, const string& mySid, Rate dataRate, bool& sameOrDependantRwysOut);

    string getCorrectTTOT_Windowed(string TTOTInitial, bool hasManualCtot, const vector<Plane>& planes, int rateHour,
                                   const string& callsign, const string& origin, const string& depRwy,
                                   const string& timeNow, double taxiTime, const string& mySid,
                                   bool aicraftInFinalTimesList);

    void OnFunctionCall(int FunctionId, const char* ItemString, POINT Pt, RECT Area);

    string getFromXml(string xpath);

    int getDeIceId(string callsign);

    int addDeIceTime(string callsign, char wtc);

    int getDeIceTime(char wtc, int remNum, string airport = "");

    DeIceRemoteConfig getDeIceRemoteConfig(string airport);

    bool isStandDeiceReady(CFlightPlan flightPlan);

    string getDiffTOBTTSAT(string TSAT, string TOBT);

    string getDiffNowTime(string time, bool equalReturnZero, string timeNow);

    string GetTimedStatus(const string status);

    void addVatcanCtotToEvCTOT(string line);

    bool getPanelStatus();

    bool getAtfcmList();

    bool OnCompileCommand(const char* sCommandLine);

    void tryAutoSetStup(CFlightPlan fp, Plane flight);

    vector<string> splitString(const std::string& str, char delimiter);

    string getFlightStripInfo(CFlightPlan FlightPlan, int position);

    void setFlightStripInfo(CFlightPlan FlightPlan, string text, int position);

    void queueFlightStripUpdate(const string& callsign, const string& text, int position);

    void processPendingFlightStripUpdates();

    void queueDepaStripClear(const string& callsign);

    void processPendingDepaStripClears();

    void processPendingScratchpadUpdates();

    void syncAtotFromFlightStrip(CFlightPlan FlightPlan, Plane& plane);

    void syncAtotToFlightStrip(CFlightPlan FlightPlan, Plane& plane);

    void refreshActions1();

    void refreshActions3();

    void refreshMasterAirports();

    void refreshFlightTimes();

    void processVsidRequests();

    void OnFlightPlanControllerAssignedDataUpdate(CFlightPlan flightPlan, int dataType);

    void refreshActions4();

    bool setMasterAirport(string airport, string position);

    bool removeMasterAirport(string airport, string position);

    bool removeAllMasterAirports(string position);

    void removeAllMasterAirportsByAirport(string airport);

    bool setEvCtot(string callsign);

    void BuildAndEnsureLogPath(std::string& tfad);

    CRadarScreen* OnRadarScreenCreated(const char* sDisplayName, bool NeedRadarContent, bool GeoReferenced,
                                       bool CanBeSaved, bool CanBeCreated);

    // Custom block capacity management
    void setCustomBlockCapacity(const std::string& runway, int blockHour, int blockIndex, int capacity);
    int getCustomBlockCapacity(const std::string& runway, int blockHour, int blockIndex);
    void clearCustomBlockCapacity(const std::string& runway, int blockHour, int blockIndex);

    int FuncBuffer;

   protected:
    Document config;
    std::map<std::tuple<std::string, int, int>, int>
        customBlockCapacities;  // {runway, hour, blockIndex} -> custom capacity

   private:
    std::shared_ptr<interfaces::IRestClient> restclient_;
    std::chrono::steady_clock::time_point lastFlightTimesRefresh_{};
    std::mutex pendingFlightStripUpdatesMutex_;
    std::map<std::pair<string, int>, string> pendingFlightStripUpdates_;
    std::mutex pendingDepaStripClearsMutex_;
    std::unordered_set<string> pendingDepaStripClears_;

    enum class ScratchpadAction {
        SetCtot,
        SetTsat,
        RemoveCtot,
    };

    struct ScratchpadUpdate {
        std::string callsign;
        ScratchpadAction action;
        std::string value;
    };

    cdm::queue::Queue<ScratchpadUpdate> pendingScratchpadUpdates_;

    std::size_t activeAsyncTasks_ = 0;
    bool shuttingDown_ = false;
    std::mutex asyncTasksMutex_;
    std::condition_variable asyncTasksCv_;
};
