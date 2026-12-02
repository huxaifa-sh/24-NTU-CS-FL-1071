
#include <Arduino.h>
#include <WiFi.h>

// ==========================================
// PHYSICAL ESP32 WIFI CREDENTIALS
// ==========================================

// Enter your actual WiFi name and password
const char* WIFI_SSID = "muhammad";
const char* WIFI_PASSWORD = "ljms8319";

// ==========================================
// NETWORK CONFIGURATION
// ==========================================

#ifdef WOKWI_SIM

// ---------- WOKWI SIMULATION ----------

const char* ssid = "Wokwi-GUEST";
const char* password = "";

IPAddress staticIP(10, 13, 37, 200);
IPAddress gatewayIP(10, 13, 37, 1);
IPAddress subnetMask(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

#else

// ---------- PHYSICAL ESP32 ----------

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

IPAddress staticIP(10, 22, 195, 200);
IPAddress gatewayIP(10, 22, 195, 179);
IPAddress subnetMask(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

#endif

// ==========================================
// WIFI CONNECTION FUNCTION
// ==========================================

void connectWiFi() {

    Serial.println();
    Serial.println("Connecting to WiFi...");

    WiFi.mode(WIFI_STA);

    // Configure static IP
    if (!WiFi.config(
            staticIP,
            gatewayIP,
            subnetMask,
            primaryDNS,
            secondaryDNS
        )) {

        Serial.println("Static IP configuration failed!");
    }
    else {
        Serial.println("Static IP configured successfully.");
    }

    // Enable automatic reconnection
    WiFi.setAutoReconnect(true);

#ifdef WOKWI_SIM

    // Connect to Wokwi network
    WiFi.begin(ssid, password, 6);

#else

    // Connect to physical WiFi
    WiFi.begin(ssid, password);

#endif

    // Wait for connection (20 seconds maximum)
    int attempts = 0;

    while (WiFi.status() != WL_CONNECTED && attempts < 40) {

        delay(500);
        Serial.print(".");

        attempts++;
    }

    Serial.println();

    // Connection result
    if (WiFi.status() == WL_CONNECTED) {

        Serial.println();
        Serial.println("================================");
        Serial.println("   WIFI CONNECTED SUCCESSFULLY");
        Serial.println("================================");

        Serial.print("SSID: ");
        Serial.println(WiFi.SSID());

        Serial.print("ESP32 IP: ");
        Serial.println(WiFi.localIP());

        Serial.print("Gateway: ");
        Serial.println(WiFi.gatewayIP());

        Serial.print("Subnet: ");
        Serial.println(WiFi.subnetMask());

        Serial.print("DNS: ");
        Serial.println(WiFi.dnsIP());

        Serial.print("Signal Strength: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");

        Serial.println("================================");

    }
    else {

        Serial.println();
        Serial.println("WiFi Connection Failed!");
        Serial.println("Check credentials and network settings.");

    }
}

// ==========================================
// SETUP
// ==========================================

void setup() {

    Serial.begin(115200);

    delay(1500);

    Serial.println();
    Serial.println("================================");
    Serial.println("       ESP32 WIFI SETUP");
    Serial.println("================================");

#ifdef WOKWI_SIM

    Serial.println("Environment: WOKWI SIMULATION");

#else

    Serial.println("Environment: PHYSICAL ESP32");

#endif

    connectWiFi();
}

// ==========================================
// MAIN LOOP
// ==========================================

unsigned long previousReconnectAttempt = 0;

void loop() {

    if (WiFi.status() != WL_CONNECTED) {

        if (millis() - previousReconnectAttempt >= 10000) {

            previousReconnectAttempt = millis();

            Serial.println();
            Serial.println("WiFi disconnected!");
            Serial.println("Attempting reconnection...");

            WiFi.disconnect();

            delay(200);

            WiFi.begin(ssid, password);
        }

    }

    delay(100);
}
