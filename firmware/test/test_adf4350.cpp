#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "adf4350_public.h"
#include <vector>

extern void set_mock_adc_values(const std::vector<int>& values);
extern int yield_call_count;

TEST_CASE("ADF4350 get_avg_ADC tests") {
    ADF4350 adf(10, 11);
    yield_call_count = 0;

    SUBCASE("Basic average") {
        set_mock_adc_values({100, 200, 300, 400, 500, 600});
        // Average should be (100+200+300+400+500+600) / 6 = 2100 / 6 = 350
        CHECK(adf.get_avg_ADC() == 350);
        CHECK(yield_call_count == 0); // No over MAXVAL, so loop not entered
    }

    SUBCASE("Skip values over MAXVAL") {
        // Assume MAXVAL is 1500
        set_mock_adc_values({100, 1600, 1700, 200, 300, 400, 500, 600});
        // 1600, 1700 skipped. Then it reads 200.
        // Sum = 100+200+300+400+500+600 = 2100 / 6 = 350
        CHECK(adf.get_avg_ADC() == 350);
        CHECK(yield_call_count == 2); // Loop entered twice
    }
}
