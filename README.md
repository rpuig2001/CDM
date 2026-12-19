# CDM plugin V2
CDM is an Euroscope plugin based on the real life CDM tool that allows us to improve the departure flows at airports.

- If you want to support the development, you can do it in: https://ko-fi.com/rpuig
- vIFF Website: https://viffsys.com
- vIFF Discord server: https://discord.gg/g4zj7YqT5r

CDM includes the following times:
- EOBT: Estimated off block time.
- TOBT: Target off block time.
- TSAT: Target Start-Up Approval Time.
- TTOT: Target Take Off Time.
- TSAC: Target Start-Up Approval Communicated.
- ASAT: Actual Start-Up Approval Time.
- ASRT: Actual Start-Up Request Time.
- CTOT: Calculated Take Off Time.


## ATFCM Local ATC Filter

In the `.cdm atfcm` panel, uncheck **Show departures with local ATC** to
show only flights whose departure has no matching controller or ATIS. The first
four callsign characters are matched to the departure ICAO, including positions
such as `EDDM_2_GND`. All facilities are included.

The VATSIM data feed is checked every five minutes while the ATFCM panel is in
use. Until a successful check, or if the last successful check is over five
minutes old, the filtered view hides flights rather than assuming ATC is offline.
The checkbox is checked by default to preserve the existing view.

## How to use:
- Load up the plugin.
- If there is no master controller, you should use the command ``.cdm master {airport}`` of the airport you want to become the master. You can have as many airports as you want, but there can ony be **1 MASTER at the same time** (The MASTER should be DELIVERY or the lowest ATC position to have access to all CDM actions).
- All items and actions available:

- EOBT

  ![image](https://user-images.githubusercontent.com/68125167/210136450-3b4b7fea-8f80-441a-ba3f-b95e3d8ca5d1.png)

    or

  <img width="429" height="101" alt="image" src="https://github.com/user-attachments/assets/3805fdd1-1854-4a60-b334-1442c093ea47" />


- E

  <img width="420" height="101" alt="image" src="https://github.com/user-attachments/assets/c1992494-eb94-4076-b275-2098d6aae09d" />


- TOBT

  ![image](https://user-images.githubusercontent.com/68125167/210136458-86422bb9-d3cc-4ac1-a8a1-0c25d5ac9f7b.png)

    or

  <img width="420" height="94" alt="image" src="https://github.com/user-attachments/assets/54aaf31a-e7cc-4039-94fa-160e95fee4a5" />


- TSAT

  <img width="418" height="99" alt="image" src="https://github.com/user-attachments/assets/e3aab239-ced6-4346-b768-19be7e12f117" />


- TTOT

  <img width="420" height="99" alt="image" src="https://github.com/user-attachments/assets/9fabf56d-f1b8-45a4-934a-b705f97dfc4c" />


- TSAC

  ![image](https://user-images.githubusercontent.com/68125167/210136465-21a3d004-38a0-4261-8055-c22ca424d7b1.png)

    or

  <img width="418" height="97" alt="image" src="https://github.com/user-attachments/assets/87d6a387-9769-428a-85d1-16b45aa0e675" />


- ASAT

  <img width="421" height="102" alt="image" src="https://github.com/user-attachments/assets/2ebd1c98-79e6-4b2e-8f29-b9b9d1ad805b" />


- ASRT

  ![image](https://user-images.githubusercontent.com/68125167/210136468-33b8384a-aa92-47dc-9512-ae7dbe8eaed0.png)

- CTOT

  ![image](https://user-images.githubusercontent.com/68125167/210136480-babb9ec2-6989-4302-91ac-a82de59ecadf.png)

    or

  <img width="417" height="97" alt="image" src="https://github.com/user-attachments/assets/57eddfc6-96d7-49d9-b5ae-e57faefe490e" />

 
- Network Status
  
  ![image](https://github.com/user-attachments/assets/0839e1d7-9f5a-4d95-98d3-950cb1cd299d)

- De-Ice

  ![image](https://github.com/user-attachments/assets/f557481f-5c16-4c12-a09e-871f818bc656)

- TOBT Set-By

  <img width="422" height="96" alt="image" src="https://github.com/user-attachments/assets/61560e26-0302-409f-9f3a-1988402567ae" />

- Ready Start-up

  <img width="430" height="101" alt="image" src="https://github.com/user-attachments/assets/71329668-45d3-41d0-a0b5-5b3608ca7516" />

- [2.32 WIP] Start-up Request: add the `Start-up Request` tag item and assign `Start-up Request Options` to its click action. `RST` is blue for a pilot request and green after the server reports a clearance. The airport's CDM master can click green `RST` to see the assigned frequency or select another configured frequency. Selecting a frequency sends `REQUEST/CLR-<frequency>` and sets the EuroScope start-up ground state. Server mode must be enabled.


- Extra (All CDM Option in one Menu)

  ![image](https://user-images.githubusercontent.com/68125167/210136505-9b46b673-537d-4e2c-86aa-be36add431dd.png)



## MASTER AND SLAVE:
- Master: The master is the "admin" of the CDM and is the only controller who calculates the CDM times.
  - Use ``.cdm master {airport}`` command (**ONLY 1 CONTROLLER CAN BE THE MASTER AT THE SAME TIME, in case of an alreadz existing master. CDM will not be able to set another master**).
- Slave: The Slave Monitors the CDM and has some limited actions.
  - Default type, so, you don't need to change anything unless you are now a master, where you can use ``.cdm slave {airport}`` command.

### HOW TO DO A CONTROLLER CHANGE CORRECTLY:
1. The **Old controller** changes to Slave with command ``.cdm slave``.
3. Once there are no master controllers, the **new controlles** gets the master "rol" with the command ``.cdm master {airport}``.
4. That's it!

## Define configurations

### Colors.txt
  - color1 = DARK GREEN
  - color2 = LIGHT GREEN
  - color3 = GREY
  - color4 = ORANGE
  - color5 = YELLOW
  - color6 = DARKYELLOW
  - color7 = RED
  - color8 = EOBT STATIC COLOR
  - color9 = TTOT STATIC COLOR
  - color10 = ASRT STATIC COLOR
  - color11 = CTOT STATIC COLOR
  - color12 = CHANGES TOBT, TSAT and ASAT to the defined color WHEN S/U STATUS IS SET
  - color15 = START-UP REQUEST COLOR (default light blue, `color15:64,160,255`). Cleared requests use color1 (green).
 
### CDMconfig.xml
  - [2.32 WIP] [OPTIONAL] Enable `<vSidRequests mode="true" />` to forward pilot `STUP`, `PUSH` and `TAXI` requests to vSID as startup, pushback and taxi requests. Disabled by default. This requires vSID to be loaded with the departure airport active and its startup, pushback and taxi request lists enabled. The CDM master sends each request once; server mode and an active radar screen are required.
  - [2.32 WIP] [OPTIONAL] Configure start-up clearance frequencies by airport. Airports without entries have no frequency menu. The plugin polls configured airports and master airports for start-up requests.

    ```xml
    <StartupFrequencies>
      <Airport icao="EDDF">
        <Frequency value="121.855" />
        <Frequency value="121.655" />
        <Frequency value="121.955" />
        <Frequency value="121.755" />
        <Frequency value="121.925" />
      </Airport>
      <Airport icao="EDDS">
        <Frequency value="121.705" />
      </Airport>
    </StartupFrequencies>
    ```
  - Normal Visibility Operations Rate/hour (ex. rate ops="40").
  - Low Visibility Operations Rate/hour (ex. rateLvo ops="10").
  - Default Runway Pressure in minutes (ex. `<runwayPressure minutes="15"/>`). Use `-1` to disable runway pressure everywhere. With a default of `0` or greater, a positive rate.txt runway value or runtime runway override can enable pressure; omitted values use the default.
  - Real Mode to calculate times automatically from the sent EOBT (**DISABLED:** realMode mode="false" and **ENABLED:** realMode mode="true").
  - Block Movement Index Mode to calculate times as "windows" (**DISABLED:** bmi mode="false" and **ENABLED:** bmi mode="true").
  - Pilot Tobt to enable/disable the automatic update of TOBT by Pilots (**DISABLED:** pilotTobt mode="false" and **ENABLED:** pilotTobt mode="true").
  - Auto ATOT to enable/disable automatic update TTOT when "DEPA" sts is set (**DISABLED:** autoAtot mode="false" and **ENABLED:** autoAtot mode="true").
  - Invalidate flight at tsat will invalidate flights at TSAT+6 (ex. invalidateAtTsat mode=true). By setting "asrt" it will not invalidate at TSAT+6 if ASRT is set.
  - Invalidate flight at tobt will invalidate flights at TOBT+5 (ex. invalidateAtTobt mode=true).
  - When Ready TOBT is pressed, automatically set the TSAC as the calculated TSAT (ex. readySetTsac mode=true).
  - [OPTIONAL] Recalculate the background sequence immediately after a TOBT update and send the resulting OBT once (DISABLED by default; enable with recalculateOnTobtUpdate mode="true").
  - [OPTIONAL] Rates URL (ex. Rates url="https://........"), if no URL needed, just leave it blank (ex. Rates url="") and the file will be used.
  - [OPTIONAL] Taxizones URL (ex. Taxizones url="https://........"), if no URL needed, just leave it blank (ex. Taxizones url="") and the file will be used.
  - [OPTIONAL] Event SLOTs URL to the TXT file - Format is defined below (ex. Slot url:"https://...."), if no URL needed, just leave it blank (ex. Slots url="").
  - [OPTIONAL] sidInterval URL to the TXT file - Format is defined below (ex. sidInterval url:"https://...."), if no URL needed, just leave it blank to disable the sidInterval functionallity (ex. sidInterval url="").
  - Default taxi time in minutes when no matching taxi zone is found (ex. DefaultTaxiTime minutes="15"). This is a fallback, not an extra added to a taxi-zone time.
  - De-Ice options and time calculation are described in the [De-Ice section](#de-ice).
  - Event Mode minutes, it specifies the amount of minutes to add to all flights by default (if not configured EVENT_EXTRA_TIME in taxizones) when event mode is enabled (by command) (ex. eventModeMin time="5").
  - Refresh Time in seconds (ex. RefreshTime seconds="20").
  - Debug mode activated (true) or desactivated (false) (ex. Debug mode="false" or Debug mode="true").
  - VDGS file type: 0-None, 1-TXT, 2-JSON, 3-TXT&JSON (ex. vdgsFileType type="3").
  - [OPTIONAL] FTP host to push CDM Data (ex. ftpHost host:"ftp.aaaaaa.com") - leave it blank to use ATFCM System.
  - [OPTIONAL] FTP user to push CDM Data (ex. ftpUser user:"username") - leave it blank to use ATFCM System.
  - [OPTIONAL] FTP password to push CDM Data (ex. ftpPassword password:"&&&&&&") - leave it blank to use ATFCM System.
  - [OPTIONAL] Set only when issues with default provider - Set vIFF system URL. If empty or not set, default "https://viff-system.network" is used (Example: ```<viffSystem url="https://api.viffsys.com"```).
  - [OPTIONAL] Set only for testing or training purposes - Set custom restrictions URL. If empty or not set, default "" is used (Example: <customRestricted url="").
  - FTP/SFTP connection (sftpConnection mode="true" or sftpConnection mode="false"). By default, SFTP connection is used ("true": SFTP / "false": FTP).
  - Server Communication, enabled/disables all server features (**DISABLED:** Server mode="false" and **ENABLED:** Server mode="true").
  - SU_WAIT sets a remark in FlightStrip for external use when ready TOBT is pressed (ex. Su_Wait mode="false" or Su_Wait mode="true").
  - Flashing Mode configures the time to be flashing for: TOBT Last Min, TSAT First Min and/or TSAT Last Min (Example:  ```<flashingMode tobtLastMin= "true" tsatFirstMin="true" tsatLastMin= "true"/>```).
  - Priority for pilots who requested the TOBT via VDGS over pilots who did not. When ASRT is set, it is automatically with the priority. This functionallity Only applies for REALMODE! (Example: ```<reqTobtPriority mode="true" />```).
  - Event Priority over non CTOT flights. CTOT flights will still have priority over event (Example: ```<eventPriority mode="true" />```) - Event Slot column is not required.
  - Automatically set as TOBT the Slot provided for Event (Example: ```<autoSetTobtFromEvSlot mode="true" />```) - Event Slot column is not required.
  - Customized Private message (Example: ```<PrivateMessage text="[CDM MSG] PLEASE, MONITOR https://vats.im/vdgs FOR CDM AND ATFCM UPDATES. [END OF CDM MSG]" />```).
  - [OPTIONAL] Customized ATFCM panel private messages. `fls` for expired-slot messages and `slot` for slot-allocation messages. Supported placeholders are `{CALLSIGN}`, `{EOBT}`, `{TOBT}`, `{CTOT}` and `{REGUL}`. Example:
    ```xml
    <AtfcmPrivateMessage
        fls="[ATFCM MSG] OFF-BLOCK TIME EXPIRED - {CALLSIGN} ({EOBT} - {TOBT}). Please update your off-block time."
        slot="[ATFCM MSG] SLOT ALLOCATION - {CALLSIGN} ({EOBT} - {TOBT}) CTOT:{CTOT} REGUL:{REGUL}. Please monitor for updates." />
    ```
  - Set the CTOT in remarks (Example: ```<remarksOptionCtot mode="true" />```).
  - Configures if TOBT updates after setting ASRT should be processed or not (TRUE: NOT PROCESSED / FALSE: PROCESSED) (Example: ```<disableTobtReqAfterAsrt mode="true" />```).
  - Set the loading text while times are "processing" (Example: ```<loading text="...." />```)
  - [OPTIONAL] Display the EOBT with ```color14``` to indicate that the EOBT is in the far future or in the past. The configured color will be displayed when nonCdmEarlyClearenceColor > 0 AND is not FLS AND Clearence Flag is not set. Between EOBT-5 and EOBT+nonCdmEarlyClearenceColor the color will not be displayed (Example: ```<nonCdmEarlyClearenceColor minutes="30" />```).
 
### taxizones.txt
  - You can define a zone with an specific taxiTime with the following specifications:
  -  With de-ice taxi definitions and EVENT_EXTRA_TIME: ``AIRPORT:RUNWAY:BOTTOM_LEFT_LAT:BOTTOM_LEFT_LON:TOP_LEFT_LAT:TOP_LEFT_LON:TOP_RIGHT_LAT:TOP_RIGHT_LON:BOTTOM_RIGHT_LAT:BOTTOM_RIGHT_LON:TAXITIME:REM1_TAXI,REM2_TAXI,REM3_TAXI,REM4_TAXI,REM5_TAXI:EVENT_EXTRA_TIME``.
  -  With de-ice taxi definitions and no EVENT_EXTRA_TIME: ``AIRPORT:RUNWAY:BOTTOM_LEFT_LAT:BOTTOM_LEFT_LON:TOP_LEFT_LAT:TOP_LEFT_LON:TOP_RIGHT_LAT:TOP_RIGHT_LON:BOTTOM_RIGHT_LAT:BOTTOM_RIGHT_LON:TAXITIME:REM1_TAXI,REM2_TAXI,REM3_TAXI,REM4_TAXI,REM5_TAXI``.
  -  With no de-ice taxi definitions and no EVENT_EXTRA_TIME: ``AIRPORT:RUNWAY:BOTTOM_LEFT_LAT:BOTTOM_LEFT_LON:TOP_LEFT_LAT:TOP_LEFT_LON:TOP_RIGHT_LAT:TOP_RIGHT_LON:BOTTOM_RIGHT_LAT:BOTTOM_RIGHT_LON:TAXITIME``.

  ex:
  - with de-ice taxi definitions and EVENT_EXTRA_TIME: ``LEBL:25L:41.286876:2.067318:41.290236:2.065955:41.295688:2.082523:41.292662:2.084613:10:7,4,2,0,0:12``.
  - with de-ice taxi definitions and no EVENT_EXTRA_TIME: ``LEBL:25L:41.286876:2.067318:41.290236:2.065955:41.295688:2.082523:41.292662:2.084613:10:7,4,2,0,0``.
  - With no de-ice taxi definitions and no EVENT_EXTRA_TIME: ``LEBL:25L:41.286876:2.067318:41.290236:2.065955:41.295688:2.082523:41.292662:2.084613:10``.
  - If no matching taxi-zone area is found, the configured `DefaultTaxiTime` is used.
  - If eventMode activated and EVENT_EXTRA_TIME not defined, then eventModeTime (from CDMConfig.xml) is used.
  - See the [De-Ice section](#de-ice) for how `TAXITIME`, `REMx_TAXI`, and the de-ice settings affect the calculated taxi time.

### De-Ice

The **De-Ice** tag lets the controller choose `NONE`, a remote pad (`REM1`–`REM5`), or `STND` (de-icing at the stand). The selected option affects how de-icing and taxi time contribute to the flight's departure sequence.

#### Settings

- `<DeIceTimes>` sets the de-icing duration in minutes by aircraft WTC. Defaults are 5 minutes for light, 9 for medium, 12 for heavy, and 15 for super. Example: `<DeIceTimes light="5" medium="9" heavy="12" super="15"/>`.
- **Actual behavior:** A root-level `<DeIceRemTaxi>` configures up to five remote pads (`REM1`–`REM5`) globally. `remXName` sets the menu label and `remX` sets the additional taxi minutes for that pad. Unspecified allowances default to 0. Existing root-only configuration continues to work unchanged.
- **WIP 2.33:** Nested `<Airport icao="...">` elements allow names and allowances to be overridden per airport. Each airport starts with the root-level values; attributes omitted from its entry inherit those values. Set a pad's `remXName` to an empty string to disable that pad at that airport.

  ```xml
  <DeIceRemTaxi rem1Name="REMOTE 1" rem1="0" rem2Name="REMOTE 2" rem2="0">
    <Airport icao="LEBL" rem1Name="NORTH PAD" rem1="4" rem2Name="" />
    <Airport icao="LEPA" rem1Name="PAD A" rem1="2" />
  </DeIceRemTaxi>
  ```

  In this example, LEBL offers only REM1, labelled `NORTH PAD` with a 4-minute allowance; REM2 is disabled there. At LEPA, REM1 uses its airport-specific values and REM2 inherits the root defaults. Airports without an `<Airport>` entry use the root-level configuration for all pads.
- `<DeIceStandStart minutes="5"/>` controls when the stand de-ice status turns green: at scheduled TSAT minus the WTC de-icing duration minus this value. The default is 5 minutes; set `minutes="-1"` to disable the readiness indication.

#### Taxi-Time Calculation

For a flight inside a matching airport/runway taxi zone:

- `TAXITIME` is the normal zone taxi time.
- If a remote pad is selected and its `REMx_TAXI` value is numeric, that value **replaces** `TAXITIME`. If it is missing or invalid, the calculation falls back to `TAXITIME`.
- For remote de-icing, add the aircraft's WTC-specific `DeIceTimes` duration and the selected pad's XML `DeIceRemTaxi/remX` allowance. The XML allowance is additional; it does not replace `REMx_TAXI` or `TAXITIME`.
- When Event Mode is enabled, also add the zone's `EVENT_EXTRA_TIME`; if that field is omitted, use the configured event-mode minutes. When Event Mode is off, no event-time addition is made.
- `DefaultTaxiTime` is a fallback when no matching taxi zone is found. It is not added to a zone's taxi time.

Example: a medium aircraft uses REM1 in a zone with `TAXITIME=10` and `REM1_TAXI=7`. With the default medium de-ice duration of 9 minutes and XML `rem1="4"`, the calculated taxi/de-ice time is `7 + 9 + 4 = 20` minutes. If Event Mode is enabled and that zone has `EVENT_EXTRA_TIME=12`, the total is 32 minutes. If `REM1_TAXI` is absent or invalid, the base instead comes from `TAXITIME`: `10 + 9 + 4 = 23` minutes before any event-time addition.

#### De-Ice Options

- `NONE`: no de-ice duration or remote-pad allowance is added; normal taxi time applies. Event-time addition still applies when Event Mode is enabled.
- `REMx`: remote de-icing. The selected pad's taxi time and de-ice duration are included in EXOT, so the gap from TSAT to TTOT includes taxiing and de-icing.
- `STND`: stand de-icing. The WTC de-ice duration is accounted for before TSAT; normal taxi time remains between TSAT and TTOT. Remote-pad allowances do not apply.

The menu labels are configurable per airport. `REM1`–`REM5` are the internal pad identifiers; each airport can display different names for them.

### rate.txt

  Format:
  `AIRPORT:A:ArrRwyList:NotArrRwyList:D:DepRwyList:NotDepRwyList:DependentRwyList:Rate_RateLvo[_RUNWAYPRESSURE]`

    - ArrRwyList -> Comma-separated list of runways (If more than 1, it will use if one, other or all selected). Enter * to disregard.

    - NotArrRwyList -> Comma-separated list of runways. Enter * to disregard.

    - DepRwyList -> Comma-separated list of runways (If more than 1, it will use if one, other or all selected). Enter * to disregard.

    - NotDepRwyList -> Comma-separated list of runways. Enter * to disregard.

    - DependentRwyList -> Comma-separated list of runways or dependant SIDs (from other runways). It will use the same sequence order for runways selected here. Enter * to disregard.

    - `Rate_RateLvo` or `Rate_RateLvo_RUNWAYPRESSURE` -> Normal rate and LVO rate, with optional runway pressure in minutes. Both forms are supported. If more than one departure runway has its own rate, define one tuple per runway separated by commas. Omitting the runway pressure value uses the CDMconfig.xml default (or the value set by `.cdm runwaypressure`). A default of `-1` disables runway pressure globally. With a default of `0` or greater, rate.txt values and runtime overrides apply; an individual runway value of `0` disables pressure for that runway unless a runtime override is set.


  Examples:

    - `LEPA:A:24L:*:D:24R,24L:*:24L,24R:30_12` (1 arr runway, 2 dep runways, 24R/L as dependant. 1 rate defined for all departures).

    - `LEPA:A:24L:*:D:24L:*:26L,LOBAR%D,GRAUS%D:30_12` (1 arr runway, 2 dep runways, 26L as dependant, LOBAR%D and GRAUS%D (being 24R departures) dependant for runway 24L. 1 rate defined for all departures).

    - `LEPA:A:24L:24R:D:24R,24L:*:*:30_12,20_7` (1 arr runway, 1 non-arrival runway, 2 dep runway, dep runways as independant, different rates defined for both dep runways).

    - `LEPA:A:24L:24R:D:24R,24L:*:*:30_12_15,20_7_10` (different normal/LVO rates and runway pressure values for each departure runway).

    - `LEPA:A:*:*:D:*:*:*:30_12` (All departures would have the same rate, doesn't matter the selected runways).

  Internal Checks:
  
  A line will be "activated" based on:

   - Runway assigned to the plane. (This runway should be in the `DepRwyList` list of the line. Which must comply with the below point).

   - Runways selected in Euroscope's Runway selector dialog (if the selected runways are in the line. If more runways in the line than selected in ES, but the selected are as `DepRwyList` in the line, it will be activated too).
   
<br>

  Important points
  - **Order of the configurations/rates is important (first line more important than last).**
  - **AIRPORTS NOT DEFINED, WILL NOT BE CONSIDERED A CDM AIRPORT.**
  - **Examples can be found in the givenfiles.**
  
  
  <br>

*Examples can be found in the givenfiles.*

## Advanced Airports (Non-ACDM) - Not yet available.
  ### What are Advanced airports within vIFF/CDM?
  Advanced airports are non-acdm, but as a difference from "standard airports" (non-ACDM and non-Advanced) they provide some information to the centralised vIFF network. In vIFF/CDM, only a more precise taxi time is provided.

  ### Required definitions within CDM Plugin
  - Taxi Zones can be configured as for CDM Airports. The only requirement, is to not configure the airports in the rate.txt file.
  - Taxizones specifications: De-ice and Extra event times are not required (as they will not affect the non-acdm handling).
  - EXOT will be provided to vIFF at the moment of connection and in case runway is changed (In Euroscope).
  - In case of no specific row found but taxizones for that airport are defined (while is not ACDM - not configured in rates.txt), the default taxi-time will be provided.

## Event SLOTs
### How does it work?
Used for the EVSLOT column with the following format: <cid>,<SLOT> or <cid>,callsign>,<slot> or <cid>,<callsign>,<departure>,<destination>,<slot>

The `EV-SLOT-IND` column displays `B` for flights with an event slot and is blank otherwise.

```
9999999,RYR2889,1705
9999999,1700
9999999,VLG11P,LEBL,LEPA,1703
9999999,1709
```
Note: In case of connection with the matched cid, departure and destination (with a different callsign) it will still be considered as matched.

## Sid Interval
### How does it work?
Used to seperate planes based on departure SID Ponint. Format:
Option1:
<ICAO_Airport>,<dep_rwy_sid1_and_sid_2>,<SID1>,<SID2>,<seperation_minutes>
example: LEPA,24R,ESPOR,BAVER,10

Option2:
<ICAO_Airport>,<dep_rwy_sid1>,<SID1>,<dep_rwy_sid2>,<SID2>,<seperation_minutes>
example: LEPA,24R,ESPOR,24L,BAVER,11

Notes:
- SID are sid points. For sid LARPA4Q, "LARPA" is used as SID, and "4Q" should not be included.
- Seperation minutes are decimals, so a decimal or non-decimal value can be set. 1.0, 7 and 15.2 are possible values.

Example:

```
LEPA,24R,ESPOR,BAVER,10
LEPA,24R,ESPOR,24L,BAVER,11
LEPA,24R,BAVER,EPAMA,15.5
```

## FTP files and format
### Files
Every airport will have a different txt file (ex. LEBL airport: CDM_data_LEBL.txt)

### TXT Format
``CALLSIGN,TOBT,TSAT,TTOT,CTOT,FlowRestrictionMessage,``
```
BAW224,183600,183600,184400,ctot,flowRestriction,
RYR22GV,183600,183700,184600,ctot,flowRestriction,
MON562,183600,183700,184800,ctot,flowRestriction,
IBE73RT,183600,184000,185000,ctot,flowRestriction,
IBE51D,183600,184200,185200,ctot,flowRestriction,
IBE3540,183600,184400,185400,ctot,flowRestriction,
EXS15G,183600,184900,185600,ctot,flowRestriction,
EXS12,183600,184700,185800,1922,London Event,
MON837,183600,185200,190000,ctot,flowRestriction,
RYR33P,183600,185200,190200,ctot,flowRestriction,
MON235N,183600,185300,190400,ctot,flowRestriction,
EZY12JM,183600,185600,190600,ctot,flowRestriction,
RYR42TQ,183600,185700,190800,ctot,flowRestriction,
BEE154A,183600,190000,191000,1924,London Event,
```

### JSON Format
```
{
   "version":1,
   "flights":[
      {
         "lat":41.2923,
         "lon":2.09795,
         "icao_type":"A320",
         "callsign":"CFG7521",
         "flight":"CFG7521",
         "tobt":"1910",
         "tsat":"1910",
         "runway":"24L",
         "sid":"MOPAS5Q"
      },
      {
         "lat":41.2915,
         "lon":2.07371,
         "icao_type":"A320",
         "callsign":"BAW483B",
         "flight":"BAW483B",
         "tobt":"1913",
         "tsat":"1913",
         "runway":"24L",
         "sid":"MOPAS5Q"
      }
   ]
}
```

## CAD - Capacity Availability Document (Server-side)
### CAD - Arrival Airports (Server-side)
To define arrival airport capacities, this Document (https://raw.githubusercontent.com/rpuig2001/Capacity-Availability-Document-CDM/main/CAD.txt) can be filled up.
It takes all the Vatsim network flight paths and calculates an arrival time. In case of the arrival time being speprated less than the minimum defined, the plane will be delayed by a CTOT.
CTOT and FM will be showing in the CDM plugin if traffic is affected.

### CAD - Airspaces (Server-side)
To define arrival airspaces capacities, this Document (https://github.com/rpuig2001/Capacity-Availability-Document-CDM/blob/main/airspaces.geojson) can be filled up.
It takes all the Vatsim network flight paths and calculates a 4D path (longitudinal, vertical and entry/exit times) based on the filed flightplan. In case the capacity of an specified sector is greater than the defined, the plane will be delayed by a CTOT.
CTOT and FM will be showing in the CDM plugin if traffic is affected.

### CAD - More info
For more information, check the CAD GitHub Repository.
https://github.com/rpuig2001/Capacity-Availability-Document-CDM

### VDGS
Pilots can use the CDM vdgs - https://vats.im/vdgs
### What can pilots see?
From  there, pilots can monitor their EOBT, TOBT, TSAT, CTOT and SID.
### What can pilots modify?
The TOBT can be modified. It will have a direct effect to the plugin if _"PilotTobt"_ option is enabled.

![image](https://github.com/user-attachments/assets/409d5241-872f-4f94-ae8f-c454cd905c48)

### Block Movement Index (BMI)
Example: 
```
rate = 40
6 Blocks.
base = 40 / 6 = 6 each.

Allocated 6*6 = 36
Remainder = 40 − 36 = 4

extras to place 4 across 6 blocks. Spacing of remainder allocation is 6/4 = 1.5 blocks:
assign 1 at block 0.
0 + 1.5 = 1.5 -> assign 1 to block 1
1.5 + 1.5 = 3.0 -> assign 1 to block 3
3.0 + 1.5 = 4.5 -> assign 1 to block 4

Capacities:
0- 00–09: 7
1- 10–19: 7
2- 20–29: 6
3- 30–39: 7
4- 40–49: 7
5- 50–59: 6
```
### Runway Pressure
Runway pressure limits how long a departure should wait for its rate-based runway slot before it is cleared for startup. It allows aircraft to be cleared earlier and wait in the runway queue, while the rate-based TTOT remains unchanged.

The departure rate determines the time spacing between aircraft:
```
spacing = 60 / departure rate
estimated queue delay = rate-based TSAT - EOBT/TOBT
startup wait = max(0, estimated queue delay - runway pressure)
```

For example, at 38 departures per hour, the spacing is `60 / 38 = 1.58` minutes. With runway pressure set to 15 minutes, `15 / 1.58 = 9.5`, so 9 aircraft fit within the runway pressure window without an additional startup wait. A 16-minute queue delay gives a 1-minute wait; an 18-minute delay gives a 3-minute wait. If the delay is 10 minutes, runway pressure adds no wait, and TSAT is no earlier than now or EOBT/TOBT.

#### CTOT Flights
For CTOT flights, the startup advance uses the average planned runway wait of nearby non-CTOT departures, rather than automatically subtracting the full runway pressure.

A departure contributes to the average only if it:
- Departs from the same airport, using the same runway or a dependent runway/SID as defined in the rate configuration.
- Has no CTOT.
- Has a TTOT between the CTOT flight's TTOT minus the configured runway pressure and that flight's TTOT, inclusive. For TTOT 12:00 and pressure 10 minutes, the window is 11:50 through 12:00. If TTOT differs from CTOT, the window follows TTOT.

Each qualifying departure contributes its own planned wait, using its own EXOT:
```
planned runway wait = max(0, TTOT - TSAT - EXOT)
startup advance = min(configured runway pressure, average planned runway wait)
CTOT flight TSAT = max(now, EOBT/TOBT, TTOT - EXOT - startup advance)
```

For example, a flight has CTOT/TTOT 12:00, EXOT 15 minutes and a runway pressure threshold of 10 minutes. Three qualifying non-CTOT departures in the 11:50-12:00 window have planned runway waits of 3, 5 and 7 minutes. Their average is 5 minutes, so the CTOT flight's TSAT becomes `12:00 - 15 - 5 = 11:40`, not 11:35. If now is already 11:42, its TSAT becomes 11:42 instead. An average of 12 minutes would be capped at the 10-minute threshold.

The default runway pressure is configured with `<runwayPressure minutes="15"/>` in CDMconfig.xml. Set the default to `-1` to disable runway pressure globally, even if rate.txt or a runtime runway override contains a positive value. With a default of `0` or greater, a runway-specific rate.txt value can override it; a runway-specific runtime command takes precedence over rate.txt. A value of `0` for an individual runway disables runway pressure for that runway.

Use `.cdm runwaypressure {minutes}` to change the default at runtime, or `.cdm runwaypressure {icao}/{rwy} {minutes}` to set a runway-specific pressure value. Use `.cdm runwaypressure {icao}/{rwy} default` to remove that runtime override and return to the rate.txt value or XML default.

### BMI Window
To open the window, use the "middle click" of your mouse of the desired airport (from the CDM airport panel):

<img width="124" height="117" alt="image" src="https://github.com/user-attachments/assets/445cf9e8-fe86-47b3-9d4a-78e8dee412dc" />


If there are no CDM listed departures, the window will be displayed as:

<img width="611" height="197" alt="image" src="https://github.com/user-attachments/assets/796f92c4-7cd9-4459-b036-fd84919e8f7d" />


As soon as departures are listed the list will be correctly displayed:

<img width="600" height="187" alt="image" src="https://github.com/user-attachments/assets/7d11089e-1150-4729-8a7d-65bf5d62e56e" />


There are several actions triggered by pressing in the "window area" (red rectangle):

<img width="598" height="186" alt="image" src="https://github.com/user-attachments/assets/7058871f-a247-41e5-84c5-5610642dd0cf" />

- MIDDLE click: Show list of flights for the selected window:

<img width="602" height="70" alt="image" src="https://github.com/user-attachments/assets/59717d7a-c62f-4cc5-8f39-7f2620b9e25a" />

- LEFT click: Decrease capacity for the selected window.
- RIGHT click: Increase capacity for the selected window.

THE ABOVE (LEFT AND RIGHT CLICK) ACTIONS ARE ONLY AVAILABLE FOR THE CDM MASTER CONTROLLER. SLAVES CAN NOT MODIFY THE CAPACITY VALUES.


After increasing/decreasing the capacity, two new actions will be available:

<img width="608" height="189" alt="image" src="https://github.com/user-attachments/assets/26f09bc8-b59d-4f87-8276-933262df6c17" />

- APPLY: will apply the changes with effect on the next internal refresh.
- REVERT: will return to the previous capacity values and changes will not be applied.

### Monitoring Window
To open the window, use the "middle click" of your mouse of the desired airport (from the CDM airport panel):

<img width="124" height="117" alt="image" src="https://github.com/user-attachments/assets/445cf9e8-fe86-47b3-9d4a-78e8dee412dc" />


If there are no CDM listed departures, the window will be displayed as:

<img width="602" height="133" alt="image" src="https://github.com/user-attachments/assets/66bb6a2c-5230-4db4-8dae-486c0a5588a4" />


As soon as departures are listed the list will be correctly displayed:
- Window1: now to now+19.
- Window2: now+20 to now+39.
- Window3: now+40 to now+59.

<img width="600" height="132" alt="image" src="https://github.com/user-attachments/assets/b125efca-60a8-4cae-a069-b970ee88d9c7" />


- By pressing the MIDDLE click in the corresponding block, the list of flights in the selected window will be displayed:

<img width="599" height="253" alt="image" src="https://github.com/user-attachments/assets/404e39ed-c8b0-4501-a61b-1e6cddda668a" />


## Commands
- ``.cdm refresh`` - Force the refresh phase to do it now.
- ``.cdm save`` - Saves data to savedData.txt.
- ``.cdm master {airport}`` - Become the master of the selected airport.
- ``.cdm slave {airport}`` - Turn back to slave of the selected airport.
- ``.cdm refreshtime {seconds}`` - It changes the refresh rate time in seconds (Default 30, MAX 99 Seconds).
- ``.cdm startupdelay {airport}/{runway} {time_start}`` - Moves all TSATs for selected airport and runway from the starting at the time_start (time_start can be a 4 digits time (2114 - 21:14 time) or 1/2 digits minutes (5 - 5min or 10 - 10 min) - WAIT SOME SECONDS TO UPDATE AFTER APPLIED. After applying, all previous insterted delays for the same runway are removed. (Ex1. ``.cdm startupdelay LEBL/24L 1100`` -> All TSATs from LEBL rwy 24L will start at 1100 // Ex2. ``.cdm startupdelay LEBL/24L 10`` -> All TSATs will start at now+10 min). To remove the "restriction" use -> ".cdm startupdelay LEBL/24L 9999" (using 9999 as time).
- ``.cdm departuredelay {airport}/{runway} {time_start}`` - Moves all TTOTs for selected airport and runway from the starting at the time_start (time_start can be a 4 digits time (2114 - 21:14 time) or 1/2 digits minutes (5 - 5min or 10 - 10 min) - WAIT SOME SECONDS TO UPDATE AFTER APPLIED. After applying, all previous insterted delays for the same runway are removed. (Ex1. ``.cdm departuredelay LEBL/24L 1100`` -> All TTOTs from LEBL rwy 24L will start at 1100 // Ex2. ``.cdm departuredelay LEBL/24L 10`` -> All TTOTs will start at now+10 min). To remove the "restriction" use -> ".cdm departuredelay LEBL/24L 9999" (using 9999 as time).
- ``.cdm lvo`` - Toggle lvo ON or OFF.
- ``.cdm realmode`` - Toggle realmode ON or OFF.
- ``.cdm server`` - Toggle server communication ON or OFF.
- ``.cdm remarks`` - Toggle set TSAT to Euroscope scratchpad ON or OFF.
- ``.cdm rmkctot`` - Toggle set CTOT to Euroscope scratchpad ON or OFF (as ".C1234).
- ``.cdm rate`` - Updates rates values from rate.txt.
- ``.cdm runwaypressure {minutes}`` - Changes the default runway pressure at runtime; set -1 to disable it globally, regardless of rate.txt values or runway overrides. A default of 0 allows a positive rate.txt value or runway override to enable it.
- ``.cdm runwaypressure {icao}/{rwy} {minutes}`` - Sets a runtime runway pressure value for one runway. This takes precedence over rate.txt and the XML default.
- ``.cdm runwaypressure {icao}/{rwy} default`` - Removes that runway's runtime override and restores its rate.txt value or XML default.
- ``.cdm flow`` - Reloads the flow data (Otherwise it's automatically reloaded every 5 min).
- ``.cdm event`` - Toggle Event Mode ON or OFF (adds extra min to taxi time of all flights).
- ``.cdm recover`` - In case of of CTD, it tries to recover the latest time status backed up in the server. Example: ``.cdm recover LEBL``.
- ``.cdm panel`` - Show or hide the CDM Airport Panel.
- ``.cdm atfcm`` - Show or hide the ATFCM Flight List.
- ``.cdm help`` - Sends a message with the available commands.

## Functions and colors:

- Column EOBT: It gets the EOBT set by the pilot in the flightplan.
  - NOTES:
    - If **RealMode** is enabled, when the pilot send a new EOBT, then it will show with ``color4`` (Default ORANGE) when **EOBT is different than TOBT**.
  - Functions
    - ``Edit EOBT`` -> Sets EOBT to the specified time (4 digits).
    - ``Ready EOBT`` -> Sets EOBT to "now" and REA status.
  - Colors:
    - ``color8`` -> Default.
    - ![#BE0000](https://img.shields.io/badge/-BE0000) ``RED`` -> FlightPlan SUSPENDED.

- Column TOBT: If realMode is disabled, TOBT will calculate TSAT and TTOT from the TOBT time. To delete it simple edit the time and press enter deleting the content.
  - NOTES:
    - If there is no ASRT or "Ready Start-up GREEN", at TOBT+5, TSAT and other times will be invalidated.
    - To add a TOBT while realMode is DISABLED, use the Ready TOBT Function to set the actual time as a TOBT or the Edit TOBT to set a 4 digits time.
    - If realMode is enable it will ONLY set the EOBT as TOBT when the first flightplan is recived, if the EOBT is changed the TOBT will not change automatically and you can use other functions such as the EOBT to TOBT Function to move it through. (EOBT will have a different color to say you that there's a new time sent by the pilot).
  - Functions:
    - ``Ready TOBT`` -> Sets TOBT to the actual time and sends a CDM-Network REA message (for CTOT improvement).
    - ``Edit TOBT`` -> Sets TOBT to the specified time (4 digits).
  - Colors:
    - ![#8fd894](https://img.shields.io/badge/-8fd894) `LIGHT GREEN` -> Before EOBT -5.
    - ![#00c000](https://img.shields.io/badge/-00c000) `DARK GREEN` -> After EOBT-5.
    - ![#f5ef0d](https://img.shields.io/badge/-f5ef0d) `YELLOW` -> Last minute of TOBT (with ASRT set or no).
   
(EOBT and TOBT can be combined in the same item by using E/TOBT column. This will display the EOBT for non-CDM airports and TOBT for CDM airports)

- Column E: It shows a letter depending on the plane timmings:
  - Functions:
    - NO FUNCTIONS.
  - Colors:
    - ![#00c000](https://img.shields.io/badge/-00c000) `DARK GREEN` -> Default.
  - TEXT SHOWING:
    - P: EOBT is farther than the Actual Time - 35min. TSAT, TTOT and TOBT will be showing the following character "~~" (To order them to the end of the list).
    - C: EOBT is less than 35min and TOBT hasn't expired (TOBT+6) or TSAT hasn't expired (TSAT+6).
    - I: TSAT has expired.

- Column autoStartup: Add the `autoStartup` item and bind its click action to `Toggle autoStartup`. Click to enable (`S`). When checked, a cleared flight automatically receives STUP within TSAT-5 to TSAT+6 minutes (inclusive). When unchecked, no automatic startup action occurs. Applies only to flights without an existing STUP/ST-UP, PUSH, TAXI or DEPA status. Automatic assignment happens only once per activation: clearing STUP or changing TSAT alone does not rearm it, but unchecking and checking autoStartup again allows another assignment when the conditions are met. No configuration is required.

- Column TSAT: It is the TTOT - the taxi time defined in the taxizones.txt, otherwise it sets 15min.
  - Functions:
    - NO FUNCTIONS.
  - Colors:
    - ![#8fd894](https://img.shields.io/badge/-8fd894) `LIGHT GREEN` -> From EOBT-35 to TSAT-5 and after TSAT+6 if not expired.
    - ![#00c000](https://img.shields.io/badge/-00c000) `DARK GREEN`  -> From TSAT-5 to TSAT+5.
    - ![#f5ef0d](https://img.shields.io/badge/-f5ef0d) `YELLOW` -> From TSAT+5 to TSAT+6.

- Column TTOT: The plugin calculates a TSAT based on this column, the TTOT, you can't have planes with same TTOT, the time between departures is calculated from the rate/hour. So if you need 40 departures/hour, the plugin will calculate it for you with no equal TTOTs.
  - Functions:
    - ``Edit/Set custom CDT`` -> Sets CDT as desired if CDT is available (for example, if a CDT is already used by another pilot TTOT, it would not be set as it's already in use).
  - Colors:
    - ``color9`` -> Default.

- Column TSAC: With the left click you can directly set the tsat and with the right click you can remove it or set the time you want. If this field is +/- 5min that the TSAT, the color change to orange to indicate that his TSAT has changed more than 5min.
  - Functions:
    - NO FUNCTIONS.
  - Colors:
    - ![#00c000](https://img.shields.io/badge/-00c000) `DARK GREEN` -> If between +/- 5min of TSAT.
    - ![#ed852e](https://img.shields.io/badge/-ed852e) `ORANGE` -> If +/- 5min of TSAT.

- Column ASAT: It sets the time when ST-UP, TAXI or DEPA state is set on the first time.
  - Functions:
    - NO FUNCTIONS.
  - Colors:
    - ![#00c000](https://img.shields.io/badge/-00c000) `DARK GREEN` -> If actual time < ASAT - 5min.
    - ![#f5ef0d](https://img.shields.io/badge/-f5ef0d) `YELLOW` -> From ASAT+5 to always.
   
- Column CTOC: Displays the communicated CTOT and the difference between the communicated CTOC and the CTOT (using `+` and `-` accordingly).
  - Functions:
    - Add CTOT to CTOC -> Sets actual CTOT to CTOC (removes CTOC in case of empty CTOT).
    - Remove CTOC -> Removes CTOC value.
    - Edit CTOC -> Opens popup to edit CTOC value.
    - CTOC Options -> Opens popup with the options: "Add CTOT to CTOC", "Remove CTOC" and "Edit CTOC".
  - Colors:
    - ![#ed852e](https://img.shields.io/badge/-ed852e) `ORANGE` -> If CTOT is empty and CTOC has a value, CTOC simple displays `X`.
    - ![#808080](https://img.shields.io/badge/-808080) `GREY` -> If the difference between CTOC and CTOT is `0` or within `+/- 5min`.
    - ![#ff0000](https://img.shields.io/badge/-ff0000) `RED` -> If CTOT is worse than `+5min` compared to CTOC.
    - ![#00c000](https://img.shields.io/badge/-00c000) `DARK GREEN` -> If CTOT is better than `-5min` compared to CTOC.

- Column ASRT: It shows the requested StartUp time, It can be added to the list with the toggle function or sending a REA Msg.
  - Functions:
    - ``Toggle ASRT`` -> Sets RSTUP/ASRT or removes it if already set.
  - Colors:
    - ``color10`` -> Default.
  
- Column Ready Start-up: It shows if the plane is Ready for Start-up or not together with the ASRT. (ASRT and Ready Start-up do the same, but this column is a way to represent the real "ready start-up" state from IRL because Euroscope doesn't have this state).
  - Functions:
    - ``Toggle Ready Start-up function`` -> Sets RSTUP/ASRT or removes it if already set.
  - Colors:
    - ![#00c000](https://img.shields.io/badge/-00c000) ``GREEN`` -> RSTUP is set.
    - ![#BE0000](https://img.shields.io/badge/-BE0000) ``RED`` -> RSUP is NOT set.
   
- Column De-Ice: Select `NONE`, one of the configured remote pads, or `STND`. See the [De-Ice section](#de-ice) for configuration and taxi-time behavior.
  - Functions:
    - `De-Ice Options` -> Opens the menu for selecting the de-ice mode or remote pad.
  - Colors:
    - ![#f5ef0d](https://img.shields.io/badge/-f5ef0d) `YELLOW` -> Remote or stand de-icing selected.
    - ![#00c000](https://img.shields.io/badge/-00c000) `GREEN` -> Stand de-icing is ready to start based on scheduled TSAT and configuration.

- Column TOBT-SET-BY: It shows who set the TOBT, PILOT or ATC. In case no modifications done TOBT == EOBT, then nothing is displayed.
  - Functions:
    - NO FUNCTIONS.
  - Colors:
    - ![#00c000](https://img.shields.io/badge/-00c000) ``GREEN`` -> Default.

- Column CTOT: It shows aircraft's CTOT which can be added, modified, removed or reloaded.
  - Functions:
    - ``Set/Remove MANUAL CTOT`` -> It creates or removes a CTOT for the user (Only CTOTs where TSAT>now+5min are allowed).
   
  - Colors:
    - ``color11`` -> Default.
    - ![#00c000](https://img.shields.io/badge/-00c000) `GREEN` -> ATFCM System CTOT.
    - ![#ed852e](https://img.shields.io/badge/-ed852e) `ORANGE` -> MANUAL/EVENT CTOT.
    - ![#BE0000](https://img.shields.io/badge/-BE0000) `RED` -> Flow/CAD CTOT.
   
- Column Network Status: Shows the STS from the vIFF-Network.
  - Status/Funcions:
    - ![#f5ef0d](https://img.shields.io/badge/-f5ef0d) ``REA`` -> Sends a REA message to find the best possible CTOT (Only shows in case CTOT exists).
    - ![#BE0000](https://img.shields.io/badge/-BE0000) ``FLS`` - It would be set automatically when flightplan is suspended due to TOBT, TSAT or other cases from the ATFCM System side: https://github.com/rpuig2001/CDM/wiki/vIFF-%E2%80%90-(IFPS)-Process-of-the-flight-Path#atfcm-status

- Column Network Status Airborne: Shows the STS for Airborne indication from the vIFF-Network.
  - Status/Funcions:
    - ![#00c000](https://img.shields.io/badge/-00c000) ``C`` -> Flight departed between -10 and +15 of ETOT/CTOT.
    - ![#BE0000](https://img.shields.io/badge/-BE0000) ``A`` -> Flight connected while airborne.
    - (No message means, pilot did not comply!)

- Column EvSlot: It  show ctots provided by slots (Slots url config).
  - Functions:
    - ``Add Event CTOT as MAN CTOT`` -> Set the CTOT of the tfc as a Manual CTOT (For events such as CTL or CTP) - (CTOT will only be set when CTOTs where TSAT>now+5min).
  - Colors:
    - ![#00c000](https://img.shields.io/badge/-00c000) ``GREEN`` -> Default.
   

## CDM Panel colors:
<img width="303" height="92" alt="image" src="https://github.com/user-attachments/assets/56606872-791d-46bc-97f1-d98d929dd9de" />

- Red: No master set.
- Purple: Master set by another ATC.
- Yellow: Enabling/Disabling Master.
- Green: Master Airport set by me.


## Build the project

Install vcpkg [see here (steps 1. - 2.1)](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started?pivots=shell-cmd)

Configure the project using ```cmake --preset default```

Build the DLL using ```cmake --build build --config Release```
