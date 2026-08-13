#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "adf4350.h"
#include <vector>

extern int (*mock_analogReadMilliVolts)(uint8_t pin);
extern uint32_t mock_delay_count;

// Simple state for mocks
static std::vector<int> adc_values;
static size_t adc_values_idx = 0;
uint32_t mock_delay_count = 0;

int mock_analogRead_impl(uint8_t pin) {
    if (adc_values_idx < adc_values.size()) {
        return adc_values[adc_values_idx++];
    }
    return 0; // Default fallback
}

void test_get_avg_ADC() {
    ADF4350 adf(10, 11);

    // Set up mock
    mock_analogReadMilliVolts = mock_analogRead_impl;

    // Reset state
    adc_values.clear();
    adc_values_idx = 0;
    mock_delay_count = 0;

    // Test 1 (Happy Path)
    adc_values = {100, 200, 300, 400, 500, 600};
    int avg = adf.get_avg_ADC();
    CHECK(avg == 350); // (100+200+300+400+500+600)/6
    CHECK(mock_delay_count == 0);

    // Reset state for next test
    adc_values.clear();
    adc_values_idx = 0;
    mock_delay_count = 0;

    // Test 2 (Edge Case - Retry loop > MAXVAL)
    // First read: 1600 (invalid), second: 1700 (invalid), third: 100 (valid) -> delay called twice
    // Then 5 more valid reads: 200, 300, 400, 500, 600
    adc_values = {1600, 1700, 100, 200, 300, 400, 500, 600};
    avg = adf.get_avg_ADC();
    CHECK(avg == 350); // Should be same average
    CHECK(mock_delay_count == 2);
}

TEST_CASE("Testing get_avg_ADC") {
    test_get_avg_ADC();
}
