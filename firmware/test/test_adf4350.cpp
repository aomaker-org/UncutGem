#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Arduino.h"
#include "adf4350.h"

// Clear the mocked delay calls and analog values before each test
void reset_mocks() {
    mocked_delay_calls = 0;
    std::queue<int> empty;
    std::swap(mocked_analog_values, empty);
}

void test_get_avg_ADC() {
    ADF4350 adf(5, 34); // dummy pins

    reset_mocks();

    // The method takes 6 readings and averages them.
    // Let's mock 6 valid values: 1000, 1100, 1200, 1300, 1400, 1500
    // The sum is 7500, average is 1250.
    mocked_analog_values.push(1000);
    mocked_analog_values.push(1100);
    mocked_analog_values.push(1200);
    mocked_analog_values.push(1300);
    mocked_analog_values.push(1400);
    mocked_analog_values.push(1500);

    int avg = adf.get_avg_ADC();
    CHECK(avg == 1250);
    CHECK(mocked_delay_calls == 0);
}

void test_get_avg_ADC_timeout() {
    ADF4350 adf(5, 34); // dummy pins

    reset_mocks();

    // The method takes 6 readings. We will make the very first reading
    // return a high value (>1500) forever to trigger the timeout.
    // The timeout is 1000 loop iterations. Since each iteration checks once,
    // it will read the initial val, then read 1000 more times in the while loop.
    // So 1001 reads per loop, total for 6 loops is 6006 reads.
    // We can just push a ton of MAXVAL+1 to the queue or rely on analogReadMilliVolts
    // doing something if empty? The mock returns 0 if empty.
    // Let's modify the mock to just return 1600 if empty for this test, or we can just
    // push 6006 values. Pushing 6006 values is safer.
    for (int i = 0; i < 6006; ++i) {
        mocked_analog_values.push(1600);
    }

    int avg = adf.get_avg_ADC();

    // It should timeout, so the value added will be 1600 each time.
    // 6 * 1600 / 6 = 1600
    CHECK(avg == 1600);

    // There are 6 loops, each has a timeout of 1000, so delay(1) should be called 6000 times.
    CHECK(mocked_delay_calls == 6000);
}

TEST_CASE("ADF4350 get_avg_ADC normal operation") {
    test_get_avg_ADC();
}

TEST_CASE("ADF4350 get_avg_ADC timeout") {
    test_get_avg_ADC_timeout();
}
