#include <WiFi.h>

const char* ssid = "ESP32-NET17";
const char* password = "ESP32-G17";

WiFiServer server(80);

String header;

String statePin16 = "off";
String statePin17 = "off";

const int ledPin16 = 25;
const int ledPin17 = 32;

unsigned long currentTime = millis();
unsigned long previousTime = 0;
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);

  pinMode(ledPin16, OUTPUT);
  digitalWrite(ledPin16, LOW);

  pinMode(ledPin17, OUTPUT);
  digitalWrite(ledPin17, LOW);

  WiFi.softAP(ssid, password);

  Serial.println("");
  Serial.println("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("New Client.");

    String currentLine = "";

    while (client.connected() && currentTime - previousTime <= timeoutTime) {
      currentTime = millis();

      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        header += c;

        if (c == '\n') {
          if (currentLine.length() == 0) {

            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            if (header.indexOf("GET /16/on") >= 0) {
              statePin16 = "on";
              digitalWrite(ledPin16, HIGH);
            } else if (header.indexOf("GET /16/off") >= 0) {
              statePin16 = "off";
              digitalWrite(ledPin16, LOW);
            }

            if (header.indexOf("GET /17/on") >= 0) {
              statePin17 = "on";
              digitalWrite(ledPin17, HIGH);
            } else if (header.indexOf("GET /17/off") >= 0) {
              statePin17 = "off";
              digitalWrite(ledPin17, LOW);
            }

            client.println("<!DOCTYPE html><html>");
            client.println("<head>");
            client.println("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");

            client.println("<style>");

            client.println("body {");
            client.println("background: #0f172a;");
            client.println("font-family: Arial, sans-serif;");
            client.println("color: white;");
            client.println("margin: 0;");
            client.println("padding: 0;");
            client.println("text-align: center;");
            client.println("}");

            client.println(".container {");
            client.println("padding: 30px;");
            client.println("}");

            client.println("h1 {");
            client.println("font-size: 42px;");
            client.println("margin-bottom: 10px;");
            client.println("color: #38bdf8;");
            client.println("}");

            client.println(".subtitle {");
            client.println("color: #94a3b8;");
            client.println("margin-bottom: 40px;");
            client.println("}");

            client.println(".card {");
            client.println("background: #1e293b;");
            client.println("padding: 25px;");
            client.println("margin: 20px auto;");
            client.println("width: 300px;");
            client.println("border-radius: 20px;");
            client.println("box-shadow: 0 0 20px rgba(0,0,0,0.4);");
            client.println("}");

            client.println(".device-title {");
            client.println("font-size: 24px;");
            client.println("margin-bottom: 15px;");
            client.println("}");

            client.println(".status {");
            client.println("font-size: 18px;");
            client.println("margin-bottom: 20px;");
            client.println("}");

            client.println(".on { color: #22c55e; }");
            client.println(".off { color: #ef4444; }");

            client.println(".btn {");
            client.println("padding: 15px 30px;");
            client.println("font-size: 18px;");
            client.println("border: none;");
            client.println("border-radius: 12px;");
            client.println("cursor: pointer;");
            client.println("transition: 0.3s;");
            client.println("color: white;");
            client.println("}");

            client.println(".btn-on {");
            client.println("background: #22c55e;");
            client.println("}");

            client.println(".btn-off {");
            client.println("background: #ef4444;");
            client.println("}");

            client.println(".btn:hover {");
            client.println("transform: scale(1.05);");
            client.println("opacity: 0.9;");
            client.println("}");

            client.println("</style>");
            client.println("</head>");

            client.println("<body>");
            client.println("<div class='container'>");

            client.println("<h1>ESP32 Smart Control</h1>");
            client.println("<p class='subtitle'>Wireless Device Dashboard</p>");

            client.println("<div class='card'>");
            client.println("<div class='device-title'>Device 1</div>");

            if (statePin16 == "on") {
              client.println("<div class='status on'>STATUS: ACTIVE</div>");
              client.println("<a href=\"/16/off\"><button class='btn btn-off'>TURN OFF</button></a>");
            } else {
              client.println("<div class='status off'>STATUS: INACTIVE</div>");
              client.println("<a href=\"/16/on\"><button class='btn btn-on'>TURN ON</button></a>");
            }

            client.println("</div>");

            client.println("<div class='card'>");
            client.println("<div class='device-title'>Device 2</div>");

            if (statePin17 == "on") {
              client.println("<div class='status on'>STATUS: ACTIVE</div>");
              client.println("<a href=\"/17/off\"><button class='btn btn-off'>TURN OFF</button></a>");
            } else {
              client.println("<div class='status off'>STATUS: INACTIVE</div>");
              client.println("<a href=\"/17/on\"><button class='btn btn-on'>TURN ON</button></a>");
            }

            client.println("</div>");

            client.println("</div>");
            client.println("</body></html>");

            client.println();
            break;

          } else {
            currentLine = "";
          }

        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }

    header = "";
    client.stop();

    Serial.println("Client disconnected.");
    Serial.println("");
  }
}
