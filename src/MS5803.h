/******************************************************************************
MS5803_I2C.h
Library for MS5803 pressure sensor.
Bobby Schulz @ Northern Widget LLC
6/26/2014
https://github.com/sparkfun/MS5803-14BA_Breakout

The MS5803 is a media isolated temperature and pressure sensor made by
Measurment Specialties which can be used to measure either water pressure
and depth, or baramatric (atmospheric) pressure, and altitude along with that

"Instruments register only through things they're designed to register.
Space still contains infinite unknowns."
-Mr. Spock

Distributed as-is; no warranty is given.
******************************************************************************/

#ifndef MS5803_h
#define MS5803_h

#include <Arduino.h>

// Define units for conversions.
enum temperature_units
{
    CELSIUS,
    FAHRENHEIT,
};

// Define measurement type.
enum measurement
{
    PRESSURE = 0x00,
    TEMPERATURE = 0x10
};

// Define constants for Conversion precision
enum precision
{
    ADC_256  = 0x00,
    ADC_512  = 0x02,
    ADC_1024 = 0x04,
    ADC_2048 = 0x06,
    ADC_4096 = 0x08
};

// Define address choices for the device (I2C mode)
// enum ms5803_addr
// {
//     ADDRESS_HIGH = 0x76,
//     ADDRESS_LOW  = 0x77
// };

// Commands
#define CMD_RESET 0x1E // reset command
#define CMD_ADC_READ 0x00 // ADC read command
#define CMD_ADC_CONV 0x40 // ADC conversion command

#define CMD_PROM 0xA0 // Coefficient location

#define ADDRESS_LOW 0x77
#define ADDRESS_HIGH 0x76

class MS5803
{
public:
    MS5803(uint8_t address = 0x77, int MaxPressure = 2);  // Constructor
    void reset(void);     //Reset device
    uint8_t begin(uint8_t address, int MaxPressure); // Collect coefficients from sensor
    uint8_t begin(); // Collect coefficients from sensor

    // Return calculated temperature from sensor
    float getTemperature(temperature_units units, precision _precision);
    // Return calculated pressure from sensor
    float getPressure(precision _precision);

private:
    bool KnownModel;                      // false when setModel() was given no such part
    int32_t _temperature_actual;
    int32_t _pressure_actual;

    uint8_t _address;         // Variable used to store I2C device address.
    uint16_t coefficient[8];// Coefficients;
    // The calibration constants for the part that is fitted, set by setModel()
    // and used by getMeasurements(). Every variant runs the same equations; only
    // these numbers differ, and each comes from that variant's datasheet.
    uint16_t OffShift, OffDtShift;        //OFF  = C2 << OffShift  + (C4*dT) >> OffDtShift
    uint16_t SensShift, SensDtShift;      //SENS = C1 << SensShift + (C3*dT) >> SensDtShift
    uint16_t MbarDivisor;                 // the compensated value divided by this is mbar
    uint16_t T2MultCold, T2ShiftCold;     //below 20 C
    uint16_t Off2MultCold, Off2ShiftCold;
    uint16_t Sens2MultCold, Sens2ShiftCold;
    uint16_t Off2MultVeryCold;            //below -15 C
    uint16_t Sens2MultVeryCold;
    uint16_t T2MultHot, T2ShiftHot;       //20 C and above
    uint16_t Off2MultHot;
    uint16_t PShift;                      //P = (D1*SENS/2^21 - OFF) >> PShift
    uint16_t Sens2MultVeryHot;            //above 45 C

    void getMeasurements(precision _precision);

    void setModel(int MaxPressure);   // the ConvTable row for a part's bar figure
    void sendCommand(uint8_t command);    // General I2C send command function
    uint32_t getADCconversion(measurement _measurement, precision _precision);    // Retrieve ADC result

    void sensorWait(uint8_t time); // General delay function see: delay()
};

#endif
