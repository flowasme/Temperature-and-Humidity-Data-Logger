// Temperature and humidity data logger

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// pins
const int sensorPin = 2;
const int coldLed = 3;     // blue
const int warmLed = 4;     // yellow
const int hotLed = 5;      // red
const int lowLed = 6;      // blue, humidity low
const int middleLed = 7;   // blue, humidity middle
const int highLed = 8;     // blue, humidity high
const int buzzer = 9;      // buzzer pin for alerts
const int chipSelect = 10; // for the sd card

// temperature limits or thresholds (Celsius)
const float veryColdLimit = 10;
const float coldLimit = 18;
const float hotLimit = 28;
const float veryHotLimit = 35;

// humidity limits (%)
const float veryLowLimit = 20;
const float lowLimit = 30;
const float highLimit = 60;
const float veryHighLimit = 80;

DHT sensor(sensorPin, DHT11); // creating DHT11 and LCD Screen objects, in case we want to monitor two rooms temperature and humidity, we just add another object with a diff name
LiquidCrystal_I2C screen(0x27, 16, 2);

float temperature;
float humidity;
int counter = 0;

void setup()
{
  Serial.begin(9600);

  pinMode(coldLed, OUTPUT);
  pinMode(warmLed, OUTPUT);
  pinMode(hotLed, OUTPUT);
  pinMode(lowLed, OUTPUT);
  pinMode(middleLed, OUTPUT);
  pinMode(highLed, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // check if the screen is there
  Wire.begin();
  Wire.beginTransmission(0x27);
  if (Wire.endTransmission() != 0)
  {
    Serial.println("LCD not found");
  }

  sensor.begin();
  screen.init();
  screen.backlight();

  // check the sensor
  delay(2000);
  if (isnan(sensor.readTemperature()))
  {
    Serial.println("DHT11 not found");
    screen.print("DHT11 not found");
    delay(2000);
    screen.clear();
  }

  // start the sd card
  if (!SD.begin(chipSelect))
  {
    Serial.println("SD card error");
    screen.print("SD card error");
    while (true)
      ; // stop here
  }

  // write the titles only one time
  if (!SD.exists("DHT11.csv"))
  {
    File file = SD.open("DHT11.csv", FILE_WRITE);
    file.println("time_ms,temperature_C,humidity_pct,temp_class,hum_class,alert");
    file.close();
  }
  Serial.println("time_ms,temperature_C,humidity_pct,temp_class,hum_class,alert");
}

// give a name to the temprature
String temperatureName()
{
  if (temperature <= veryColdLimit)
    return "VERY_COLD";
  if (temperature < coldLimit)
    return "COLD";
  if (temperature >= veryHotLimit)
    return "VERY_HOT";
  if (temperature >= hotLimit)
    return "HOT";
  return "WARM";
}

// same thing for humidty
String humidityName()
{
  if (humidity <= veryLowLimit)
    return "VERY_LOW";
  if (humidity < lowLimit)
    return "LOW";
  if (humidity >= veryHighLimit)
    return "VERY_HIGH";
  if (humidity >= highLimit)
    return "HIGH";
  return "MID";
}

// save one line in the sd card
void saveData(bool alert)
{
  unsigned long time = millis();

  File file = SD.open("DHT11.csv", FILE_WRITE);
  if (!file)
  {
    Serial.println("cant write on the sd card");
  }
  file.print(time);
  file.print(",");
  file.print(temperature, 1);
  file.print(",");
  file.print(humidity, 1);
  file.print(",");
  file.print(temperatureName());
  file.print(",");
  file.print(humidityName());
  file.print(",");
  file.println(alert);
  file.close(); // this line indicates that the row we just wrote onto the sd card is saved, the CSV file is separated with commas so that explains the above...

  // same thing on the serial monitor
  Serial.print(time);
  Serial.print(",");
  Serial.print(temperature, 1);
  Serial.print(",");
  Serial.print(humidity, 1);
  Serial.print(",");
  Serial.print(temperatureName());
  Serial.print(",");
  Serial.print(humidityName());
  Serial.print(",");
  Serial.println(alert);
}

// show the values on the screen
void showData()
{
  screen.setCursor(0, 0);
  screen.print("Temp: ");
  screen.print(temperature, 1);
  screen.print((char)223); // the degree symbol
  screen.print("C    ");

  screen.setCursor(0, 1);
  screen.print("Humidity: ");
  screen.print(humidity, 1);
  screen.print("%  ");
}

// turn all the leds on or off
void allLeds(int state)
{
  digitalWrite(coldLed, state);
  digitalWrite(warmLed, state);
  digitalWrite(hotLed, state);
  digitalWrite(lowLed, state);
  digitalWrite(middleLed, state);
  digitalWrite(highLed, state);
}

void loop()
{
  temperature = sensor.readTemperature();
  humidity = sensor.readHumidity();

  // check if the sensor is working
  if (isnan(temperature) || isnan(humidity))
  {
    allLeds(LOW);
    digitalWrite(buzzer, LOW);
    Serial.println("DHT read failed");
    screen.setCursor(0, 0);
    screen.print("DHT read failed ");
    delay(2000);
    return;
  }

  String temperatureText = temperatureName();
  String humidityText = humidityName();

  bool alert = temperatureText == "VERY_COLD" || temperatureText == "VERY_HOT" ||
               humidityText == "VERY_LOW" || humidityText == "VERY_HIGH";

  saveData(alert);
  showData();

  if (alert == true)
  {
    // flash 4 times (2 secondes), the farmula is 2000ms/(how many flashes and buzzes you want in 2 seconds)
    for (int i = 0; i < 4; i++)
    {
      allLeds(HIGH);
      digitalWrite(buzzer, HIGH); // buzzer on if alert
      delay(250);
      allLeds(LOW);
      digitalWrite(buzzer, LOW); // buzzer off
      delay(250);
    }
  }
  else
  {
    digitalWrite(coldLed, temperatureText == "COLD");
    digitalWrite(warmLed, temperatureText == "WARM");
    digitalWrite(hotLed, temperatureText == "HOT");

    digitalWrite(lowLed, humidityText == "LOW");
    digitalWrite(middleLed, humidityText == "MID");
    digitalWrite(highLed, humidityText == "HIGH");
    delay(2000);
  }
}


// Note: if you change something here, you might wanna do the same in the python script (filename, columns...)
