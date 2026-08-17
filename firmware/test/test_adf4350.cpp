#include "doctest.h"
#include "Arduino.h"

// Define a simple wrapper to access private methods for testing
#define private public
#include "adf4350.h"
#undef private

TEST_CASE("get_avg_ADC_happy_path") {
    ADF4350 adf(1, 2);
    while(!mock_adc_values.empty()) mock_adc_values.pop();

    mock_adc_values.push(100);
    mock_adc_values.push(200);
    mock_adc_values.push(300);
    mock_adc_values.push(400);
    mock_adc_values.push(500);
    mock_adc_values.push(600);

    int result = adf.get_avg_ADC();
    CHECK(result == (100+200+300+400+500+600)/6);
}

TEST_CASE("get_avg_ADC_with_maxval") {
    ADF4350 adf(1, 2);
    while(!mock_adc_values.empty()) mock_adc_values.pop();

    mock_adc_values.push(1600); // > MAXVAL
    mock_adc_values.push(100);
    mock_adc_values.push(200);
    mock_adc_values.push(300);
    mock_adc_values.push(1800); // > MAXVAL
    mock_adc_values.push(400);
    mock_adc_values.push(500);
    mock_adc_values.push(600);

    int result = adf.get_avg_ADC();
    CHECK(result == (100+200+300+400+500+600)/6);
}

TEST_CASE("get_avg_ADC_timeout") {
    ADF4350 adf(1, 2);
    while(!mock_adc_values.empty()) mock_adc_values.pop();

    // Fill the queue with enough values > MAXVAL to trigger the timeout for every read
    for (int i = 0; i < 700; ++i) {
        mock_adc_values.push(2000); // > MAXVAL
    }

    int result = adf.get_avg_ADC();

    // We configured it to return 0 if it times out
    CHECK(result == 0);
}
