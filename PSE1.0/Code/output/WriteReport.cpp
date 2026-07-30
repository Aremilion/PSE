#include "WriteReport.h"
#include "DesignByContract.h"

bool WriteReport::writeStatusReport(const std::vector<Meeting*>& meetings,
                                    const std::vector<Room>& rooms,
                                    const std::vector<CO2Record>& co2Records,
                                    OutputWriter* output) const {
    REQUIRE(output != nullptr, "OutputWriter cannot be null");
    output->writeStatus(meetings, rooms, co2Records);
    return true;
}

bool WriteReport::writeCO2Report(const std::vector<CO2Record>& co2Records,
                                 OutputWriter* output) const {
    REQUIRE(output != nullptr, "OutputWriter cannot be null");
    output->writeCO2(co2Records);
    return true;
}

bool WriteReport::writeCateringReport(const std::vector<CateringRecord>& cateringRecords,
                                      OutputWriter* output) const {
    REQUIRE(output != nullptr, "OutputWriter cannot be null");
    output->writeCatering(cateringRecords);
    return true;
}
