#include <gtest/gtest.h>
#include "core/StartupRequests.hpp"
#include "core/CtotScratchpad.hpp"
#include "core/BlockEligibility.hpp"
#include "core/SlotSeparation.hpp"
#include "core/PilotTobtUpdates.hpp"

TEST(PilotTobtUpdates, AcknowledgesOnlyAfterSuccessfulApplication) {
    PilotTobtUpdates updates;
    EXPECT_FALSE(updates.observe("SWR118", "1335"));
    EXPECT_EQ(updates.takePending().at("SWR118"), "1335");
    EXPECT_FALSE(updates.observe("SWR118", "1335"));
    EXPECT_EQ(updates.takePending().at("SWR118"), "1335");
    updates.applied("SWR118", "1335");
    EXPECT_TRUE(updates.observe("SWR118", "1335"));
    updates.acknowledged("SWR118", "1335");
    EXPECT_FALSE(updates.observe("SWR118", "1335"));
}

TEST(PilotTobtUpdates, NewerRequestSupersedesAnInFlightUpdate) {
    PilotTobtUpdates updates;
    EXPECT_FALSE(updates.observe("SWR118", "1330"));
    updates.takePending();
    EXPECT_FALSE(updates.observe("SWR118", "1335"));
    updates.applied("SWR118", "1330");
    EXPECT_EQ(updates.takePending().at("SWR118"), "1335");
    updates.applied("SWR118", "1335");
    EXPECT_TRUE(updates.observe("SWR118", "1335"));
    updates.acknowledged("SWR118", "1330");
    EXPECT_TRUE(updates.observe("SWR118", "1335"));
}

TEST(PilotTobtUpdates, RetriesAcknowledgementAndPreservesNewerValues) {
    PilotTobtUpdates updates;
    EXPECT_FALSE(updates.observe("SWR118", "1330"));
    updates.takePending();
    updates.applied("SWR118", "1330");
    EXPECT_TRUE(updates.observe("SWR118", "1330"));
    EXPECT_TRUE(updates.observe("SWR118", "1330"));
    EXPECT_FALSE(updates.observe("SWR118", "1335"));
    updates.acknowledged("SWR118", "1330");
    EXPECT_EQ(updates.takePending().at("SWR118"), "1335");
    updates.applied("SWR118", "1335");
    EXPECT_TRUE(updates.observe("SWR118", "1335"));
}

TEST(SlotSeparation, UsesSecondsAndRespectsMinimumSpacing) {
    std::string candidate = "180000";
    EXPECT_TRUE(separateSlot(candidate, "180000", 103));
    EXPECT_EQ(candidate, "180143");
    EXPECT_TRUE(separateSlot(candidate, "180143", 103));
    EXPECT_EQ(candidate, "180326");
    EXPECT_FALSE(separateSlot(candidate, "180143", 103));
}

TEST(SlotSeparation, HandlesBothSidesOfMidnight) {
    std::string candidate = "235930";
    EXPECT_TRUE(separateSlot(candidate, "000000", 103));
    EXPECT_EQ(candidate, "000143");
    candidate = "000000";
    EXPECT_TRUE(separateSlot(candidate, "235930", 103));
    EXPECT_EQ(candidate, "000113");
}

TEST(SlotSeparation, KeepsCandidatesOutsideTheConflictInterval) {
    std::string candidate = "175817";
    EXPECT_FALSE(separateSlot(candidate, "1800", 103));
    EXPECT_EQ(candidate, "175817");
    candidate = "175818";
    EXPECT_TRUE(separateSlot(candidate, "1800", 103));
    EXPECT_EQ(candidate, "180143");
}

TEST(SlotSeparation, IgnoresIncompleteOrInvalidSlots) {
    std::string candidate = "180000";
    EXPECT_FALSE(separateSlot(candidate, "", 103));
    EXPECT_FALSE(separateSlot(candidate, "999999", 103));
    EXPECT_FALSE(separateSlot(candidate, "18AB00", 103));
    EXPECT_EQ(candidate, "180000");
}

TEST(SlotSeparation, SequencesASustainedQueueAtSecondPrecision) {
    std::vector<std::string> slots;
    for (int flight = 0; flight < 36; ++flight) {
        std::string candidate = "180000";
        bool moved;
        do {
            moved = false;
            for (const std::string& existing : slots) {
                if (separateSlot(candidate, existing, 103)) moved = true;
            }
        } while (moved);
        slots.push_back(candidate);
    }
    EXPECT_EQ(slots[34], "185822");
    EXPECT_EQ(slots[35], "190005");
}

TEST(BlockEligibility, ExcludesDepartedAndOutOfRangeFlights) {
    EXPECT_TRUE(isEligibleForBlock(true, ""));
    EXPECT_TRUE(isEligibleForBlock(true, "TAXI"));
    EXPECT_FALSE(isEligibleForBlock(true, "DEPA"));
    EXPECT_FALSE(isEligibleForBlock(false, "TAXI"));
    EXPECT_FALSE(isEligibleForBlock(false, "DEPA"));
}

TEST(StartupRequests, ConfirmedRemovalOnlyRemovesStartupRequests) {
    std::unordered_map<std::string, std::string> requests = {
        {"REQUESTED", "STUP"}, {"CLEARED", "CLR-123.450"}, {"OTHER", "PUSH"}
    };

    EXPECT_TRUE(applyConfirmedStartupRemoval(requests, "REQUESTED"));
    EXPECT_TRUE(applyConfirmedStartupRemoval(requests, "CLEARED"));
    EXPECT_FALSE(applyConfirmedStartupRemoval(requests, "OTHER"));
    EXPECT_FALSE(applyConfirmedStartupRemoval(requests, "MISSING"));
    EXPECT_EQ(requests.size(), 1u);
    EXPECT_EQ(requests.at("OTHER"), "PUSH");
}

TEST(DeiceRequests, ExtractsOnlyTrueRequests) {
    Json::Value flights(Json::arrayValue);
    Json::Value requestedFlight;
    requestedFlight["callsign"] = "REQ123";
    requestedFlight["cdmData"]["reqDeIce"] = true;
    flights.append(requestedFlight);

    Json::Value unrequestedFlight;
    unrequestedFlight["callsign"] = "NOREQ123";
    unrequestedFlight["cdmData"]["reqDeIce"] = false;
    flights.append(unrequestedFlight);

    EXPECT_EQ(deiceRequestsFromFlights(flights), std::unordered_set<std::string>{"REQ123"});
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(CtotScratchpad, UpdatesCtotWithoutDiscardingFollowingRemarks) {
    EXPECT_EQ(ctot_scratchpad::setCtotRemark(".c1234 testremark", "2345"), ".C2345 testremark");
}

TEST(CtotScratchpad, AddsCtotBeforeExistingRemarks) {
    EXPECT_EQ(ctot_scratchpad::setCtotRemark("testremark", "2345"), ".C2345 testremark");
}

TEST(CtotScratchpad, RemovesOnlyCtotAndItsSeparator) {
    EXPECT_EQ(ctot_scratchpad::removeCtotRemark(".C1234 testremark"), ".testremark");
    EXPECT_EQ(ctot_scratchpad::removeCtotRemark(".c1234 additionalremarks"), ".additionalremarks");
    EXPECT_EQ(ctot_scratchpad::removeCtotRemark(".c1234 .additionalremarks"), ".additionalremarks");
    EXPECT_EQ(ctot_scratchpad::removeCtotRemark(".additionalremarks .C1234"), ".additionalremarks");
    EXPECT_EQ(ctot_scratchpad::removeCtotRemark(".C1234"), "");
    EXPECT_EQ(ctot_scratchpad::removeCtotRemark("testremark"), "testremark");
}