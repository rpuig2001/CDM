// De-ice time lookup tables, EvCTOT/vatCan slot parsing, panel/ATFCM display flags, and the
// `explode` string-splitting helper. Moved verbatim out of CDMSingle.cpp.
// See src/core/CDMGlobals.hpp for the shared-state rationale.

#include "CDMSingle.hpp"
#include "src/core/CDMGlobals.hpp"

int CDM::addDeIceTime(string callsign, char wtc) {
    int remNum = getDeIceId(callsign);

    if (remNum >= 0) {
        CFlightPlan flightPlan = FlightPlanSelect(callsign.c_str());
        const string airport = flightPlan.IsValid() ? flightPlan.GetFlightPlanData().GetOrigin() : "";
        return getDeIceTime(wtc, remNum, airport);
    }
    return 0;
}

DeIceRemoteConfig CDM::getDeIceRemoteConfig(string airport) {
    boost::to_upper(airport);
    auto configured = deIceRemoteConfigs.find(airport);
    if (configured != deIceRemoteConfigs.end()) return configured->second;

    DeIceRemoteConfig defaults;
    defaults.names = {deIceTaxiRem1Name, deIceTaxiRem2Name, deIceTaxiRem3Name, deIceTaxiRem4Name,
                      deIceTaxiRem5Name};
    defaults.additionalTaxiMinutes = {deIceTaxiRem1, deIceTaxiRem2, deIceTaxiRem3, deIceTaxiRem4, deIceTaxiRem5};
    return defaults;
}

int CDM::getDeIceTime(char wtc, int remNum, string airport) {
    const int remoteAllowance = remNum >= 1 && remNum <= 5
                                   ? getDeIceRemoteConfig(airport).additionalTaxiMinutes[remNum - 1]
                                   : 0;
    if (wtc == 'L') {
        return deIceTimeL + remoteAllowance;
    } else if (wtc == 'M') {
        return deIceTimeM + remoteAllowance;
    } else if (wtc == 'H') {
        return deIceTimeH + remoteAllowance;
    } else if (wtc == 'J') {
        return deIceTimeJ + remoteAllowance;
    }

    return deIceTimeM;
}

bool CDM::isStandDeiceReady(CFlightPlan flightPlan) {
    if (deIceStandStartMinutes < 0 || !flightPlan.IsValid() || getFlightStripInfo(flightPlan, 5) != "STND") {
        return false;
    }

    string scheduledTsat = getFlightStripInfo(flightPlan, 3);
    const int position = getPlanePosition(flightPlan.GetCallsign());
    if (position >= 0 && position < static_cast<int>(slotList.size()) &&
        slotList[position].callsign == flightPlan.GetCallsign() && !slotList[position].tsat.empty()) {
        scheduledTsat = slotList[position].tsat;
    }
    if (scheduledTsat.size() < 4 || scheduledTsat.substr(0, 4).find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    const int tsatHour = stoi(scheduledTsat.substr(0, 2));
    const int tsatMinute = stoi(scheduledTsat.substr(2, 2));
    if (tsatHour > 23 || tsatMinute > 59) return false;

    const string startTime = calculateLessTime(
        scheduledTsat.substr(0, 4) + "00",
        getDeIceTime(flightPlan.GetFlightPlanData().GetAircraftWtc(), 0) + deIceStandStartMinutes);
    const string currentTime = GetTimeNow();
    if (currentTime.size() < 4) return false;

    int minutesFromStart = GetDifferenceTimeHHMMSS(currentTime.substr(0, 4) + "00", startTime, true);
    if (minutesFromStart > 720) minutesFromStart -= 1440;
    else if (minutesFromStart < -720) minutesFromStart += 1440;
    return minutesFromStart >= 0;
}

void CDM::addVatcanCtotToEvCTOT(string line) {
    // Expected:
    //  - "vatcan,ctot"
    //  - "vatcan,callsign,ctot"
    //
    // Store as:
    //  [0] vatcan
    //  [1] callsign ("" if not provided)
    //  [2] departure ICAO ("" if not provided)
    //  [3] destination ICAO ("" if not provided)
    //  [4] ctot

    const auto parts = explode(line, ',');

    if (parts.size() == 2) {
        slotFile.push_back({parts[0], "", "", "", parts[1]});
    } else if (parts.size() == 3) {
        slotFile.push_back({parts[0], parts[1], "", "", parts[2]});
    } else if (parts.size() == 5) {
        slotFile.push_back({parts[0], parts[1], parts[2], parts[3], parts[4]});
    } else {
        return;
    }
}

bool CDM::getPanelStatus() { return showPanel; }

bool CDM::getAtfcmList() { return showAtfcmList; }

vector<string> CDM::explode(std::string const& s, char delim) {
    std::vector<std::string> result;
    std::istringstream iss(s);

    for (std::string token; std::getline(iss, token, delim);) {
        result.push_back(std::move(token));
    }

    return result;
}
