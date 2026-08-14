#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Arduino.h"
#include "adf4350.h"
#include <queue>

extern std::queue<int> mock_analog_read_values;
extern int default_analog_read_value;

void test_get_avg_ADC() {
    ADF4350 pll(0, 0); // LEPin, ADCpin

    // Clear mock state
    std::queue<int> empty;
    std::swap(mock_analog_read_values, empty);
    default_analog_read_value = 0;

    SUBCASE("Normal average calculation") {
        for (int i = 0; i < 6; i++) {
            mock_analog_read_values.push(100 + i * 10);
        }
        // Values: 100, 110, 120, 130, 140, 150
        // Sum = 750
        // Average = 750 / 6 = 125
        CHECK(pll.get_avg_ADC() == 125);
    }

    SUBCASE("Infinite loop edge case with invalid readings") {
        // Values > MAXVAL (1500)
        mock_analog_read_values.push(2000);
        mock_analog_read_values.push(1600);
        mock_analog_read_values.push(1501);

        // Followed by valid readings
        for (int i = 0; i < 6; i++) {
            mock_analog_read_values.push(1000);
        }

        // Expected output is 1000, since invalid readings > MAXVAL should be dropped
        CHECK(pll.get_avg_ADC() == 1000);
    }
}

TEST_CASE("ADF4350::get_avg_ADC tests") {
    test_get_avg_ADC();
}
