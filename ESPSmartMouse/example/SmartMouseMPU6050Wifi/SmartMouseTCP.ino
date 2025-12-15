#include <WiFi.h>
#include <Wire.h>
#include <MPU6050.h>

const char *ssid = "Your_WiFi_Name";
const char *password = "Your_WiFi_Password";

WiFiServer server(1234);
MPU6050 mpu;

#define BUTTON_PIN 25

void setup()
{
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    Serial.begin(115200);

    // I2C initialization
    Wire.begin(21, 22);

    mpu.initialize();
    if (!mpu.testConnection())
    {
        Serial.println("MPU6050 connection failed");
    }

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
    }

    Serial.print("ESP IP: ");
    Serial.println(WiFi.localIP());

    server.begin();
}

void loop()
{
    WiFiClient client = server.available();

    if (client)
    {
        while (client.connected())
        {
            int16_t ax, ay, az;
            mpu.getAcceleration(&ax, &ay, &az);

            float x = ax / 16384.0;
            float y = ay / 16384.0;
            float z = az / 16384.0;
            float b = digitalRead(BUTTON_PIN);

            client.printf("%.3f,%.3f,%.3f,%.3f\n", x, y, z, b);
            delay(1);
        }

        client.stop();
        Serial.println("Client disconnected");
    }
}
