// configure your connection here
#define USE_EDUROAM 1
#define WIFI_USER ""
#define WIFI_SSID ""
#define WIFI_PASS ""
// end of configuration

#include "WiFi.h"
#include "time.h"
#include <SPI.h>
#include <TFT_eSPI.h> // Graphics and font library for ST7735 driver chip

TFT_eSPI tft = TFT_eSPI();  // Invoke library, pins defined in User_Setup.h

#if USE_EDUROAM
#include "esp_eap_client.h"
const char* ssid = "eduroam";
const char* user = WIFI_USER;
#else
const char* ssid = WIFI_SSID;
#endif

const char* pass = WIFI_PASS;
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 0;
const int   daylightOffset_sec = 3600;

#define TFT_GREY 0xBDF7
//first clock declaration
float sx = 0, sy = 1, mx = 1, my = 0, hx = -1, hy = 0;    
float sdeg=0, mdeg=0, hdeg=0;
uint16_t osx=64, osy=64, omx=64, omy=64, ohx=64, ohy=64;  \
uint16_t x0=0, x1=0, yy0=0, yy1=0;
uint32_t targetTime = 0;   
            
// second clock declaration
uint16_t x0_2, y0_2, x1_2, y1_2, centerX = 64, centerY = 180;
float sdeg2, mdeg2, hdeg2;
float sx2, sy2, mx2, my2, hx2, hy2;
int16_t osx2, osy2, omx2, omy2, ohx2, ohy2;
float clockScale = 0.5;
bool initial = true;

static uint8_t conv2d(const char* p) {
  uint8_t v = 0;
  if ('0' <= *p && *p <= '9')
    v = *p - '0';
  return 10 * v + *++p - '0';
}

uint8_t hh=conv2d(__TIME__), mm=conv2d(__TIME__+3), ss=conv2d(__TIME__+6);  // Get H, M, S from compile time



void printLocalTime()
{
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){
    Serial.println("Failed to obtain time");
    return;
  }
  
  Serial.println(&timeinfo, "%H:%M:%S");
}
// dump some details of the WiFi connection (if any) to the serial line
void print_wifi_info ()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.print("Connected to WiFi network: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Gateway address: ");
    Serial.println(WiFi.gatewayIP());
    Serial.print("Subnet mask: ");
    Serial.println(WiFi.subnetMask());
    Serial.print("MAC address: ");
    Serial.println(WiFi.macAddress());
  }
  else
  {
    Serial.println("WiFi not connected");
    Serial.print("MAC address: ");
    Serial.println(WiFi.macAddress());
  }
}

void wifi_connect ( float timeout = 15 )
{
  unsigned long deadline;

  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);

#if USE_EDUROAM
  Serial.printf("Connecting to eduroam as user %s\n", user);
  esp_eap_client_set_identity((uint8_t *)user, strlen(user));
  esp_eap_client_set_username((uint8_t *)user, strlen(user));
  esp_eap_client_set_password((uint8_t *)pass, strlen(pass));
  esp_wifi_sta_enterprise_enable();
  WiFi.begin(ssid);
#else
  Serial.printf("Connecting to %s\n", ssid);
  WiFi.begin(ssid, pass);
#endif
  
  deadline = millis() + (unsigned long)(timeout * 1000);

  while ((WiFi.status() != WL_CONNECTED) && (millis() < deadline))
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  print_wifi_info();
}

void setup()
{
  Serial.begin(115200);
  wifi_connect ();
  Serial.println("CONNECTED");
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  printLocalTime();
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_GREY);
  tft.setTextColor(TFT_GREEN, TFT_GREY);  // Adding a black background colour erases previous text automatically
  
  // Draw first clock face
  tft.fillCircle(64, 64, 61, TFT_BLUE);
  tft.fillCircle(64, 64, 57, TFT_BLACK);
  // Draw second clock face
  tft.fillCircle(centerX, centerY, 61 * clockScale, TFT_BLUE);
  tft.fillCircle(centerX, centerY, 57 * clockScale, TFT_BLACK);

  // Draw 12 lines
  for(int i = 0; i<360; i+= 30) {
    sx = cos((i-90)*0.0174532925);
    sy = sin((i-90)*0.0174532925);
    //first clock
    x0 = sx*57+64;
    yy0 = sy*57+64;
    x1 = sx*50+64;
    yy1 = sy*50+64;
    tft.drawLine(x0, yy0, x1, yy1, TFT_BLUE);
    //second clock
    x0_2 = sx * 57 * clockScale + centerX;
    y0_2= sy * 57 * clockScale + centerY;
    x1_2= sx * 50 * clockScale + centerX;
    y1_2 = sy * 50 * clockScale + centerY;
    tft.drawLine(x0_2, y0_2, x1_2, y1_2, TFT_BLUE);
}
// Draw 60 dots
  for(int i = 0; i<360; i+= 6) {
    sx = cos((i-90)*0.0174532925);
    sy = sin((i-90)*0.0174532925);
    //first clock
    x0 = sx*53+64;
    yy0 = sy*53+64;
    //second clock
    x0_2 = sx * 53 * clockScale + centerX;
    y0_2 = sy * 53 * clockScale + centerY;
    tft.drawPixel(x0, yy0, TFT_BLUE);
    tft.drawPixel(x0_2, y0_2, TFT_BLUE);
    if(i==0 || i==180) 
    {
      tft.fillCircle(x0, yy0, 1, TFT_CYAN);
      tft.fillCircle(x0_2, y0_2, 1, TFT_CYAN);
    }
    if(i==0 || i==180) 
    {
    tft.fillCircle(x0+1, yy0, 1, TFT_CYAN);
    tft.fillCircle(x0_2 + 1, y0_2, 1, TFT_CYAN);
    }
    if(i==90 || i==270) 
    {
      tft.fillCircle(x0, yy0, 1, TFT_CYAN);
      tft.fillCircle(x0_2, y0_2, 1, TFT_CYAN);
    }
    if(i==90 || i==270) 
    {
      tft.fillCircle(x0+1, yy0, 1, TFT_CYAN);
      tft.fillCircle(x0_2 + 1, y0_2, 1, TFT_CYAN);
    }
  }
  sdeg2 = ss * 6;
  mdeg2 = mm * 6 + sdeg * 0.01666667;
  hdeg2 = hh * 30 + mdeg * 0.0833333;

  // Convert to positions
  sx2 = cos((sdeg - 90) * DEG_TO_RAD);
  sy2 = sin((sdeg - 90) * DEG_TO_RAD);
  osx2 = sx * 47 * clockScale + centerX;
  osy2 = sy * 47 * clockScale + centerY;

  mx2 = cos((mdeg - 90) * DEG_TO_RAD);
  my2 = sin((mdeg - 90) * DEG_TO_RAD);
  omx2 = mx * 40 * clockScale + centerX;  // Shorter minute hand
  omy2 = my * 40 * clockScale + centerY;

  hx2 = cos((hdeg - 90) * DEG_TO_RAD);
  hy2 = sin((hdeg - 90) * DEG_TO_RAD);
  ohx2 = hx * 30 * clockScale + centerX;
  ohy2 = hy * 30 * clockScale + centerY;
  //center of first clock
  tft.fillCircle(65, 65, 3, TFT_RED);
  // center of second clock
  tft.fillCircle(centerX, centerY, 3 * clockScale, TFT_RED);

  // Draw text at position 64,125 using fonts 4
  // Only font numbers 2,4,6,7 are valid. Font 6 only contains characters [space] 0 1 2 3 4 5 6 7 8 9 : . a p m
  // Font 7 is a 7 segment font and only contains characters [space] 0 1 2 3 4 5 6 7 8 9 : .
  tft.drawCentreString("Time flies",64,130,4);

  targetTime = millis() + 1000; 
}

void loop()
{
  delay(1000);
  printLocalTime();
  if (targetTime < millis()) {
    targetTime = millis()+1000;
    ss++;              // Advance second
    if (ss==60) {
      ss=0;
      mm++;            // Advance minute
      if(mm>59) {
        mm=0;
        hh++;          // Advance hour
        if (hh>23) {
          hh=0;
        }
      }
    }

    // Pre-compute hand degrees, x & y coords for a fast screen update
    sdeg = ss*6;                  // 0-59 -> 0-354
    mdeg = mm*6+sdeg*0.01666667;  // 0-59 -> 0-360 - includes seconds
    hdeg = hh*30+mdeg*0.0833333;  // 0-11 -> 0-360 - includes minutes and seconds
    hx = cos((hdeg-90)*0.0174532925);    
    hy = sin((hdeg-90)*0.0174532925);
    mx = cos((mdeg-90)*0.0174532925);    
    my = sin((mdeg-90)*0.0174532925);
    sx = cos((sdeg-90)*0.0174532925);    
    sy = sin((sdeg-90)*0.0174532925);

    if (ss==0 || initial) {
      initial = 0;
      // Erase hour and minute hand positions every minute
      tft.drawLine(ohx, ohy, 65, 65, TFT_BLACK);
      ohx = hx*33+65;    
      ohy = hy*33+65;
      tft.drawLine(omx, omy, 65, 65, TFT_BLACK);
       omx = mx*44+65;    
      omy = my*44+65;
    }
  
      tft.drawLine(ohx2, ohy2, centerX, centerY, TFT_BLACK);
      tft.drawLine(omx2, omy2, centerX, centerY, TFT_BLACK);
      tft.drawLine(osx2, osy2, centerX, centerY, TFT_BLACK);
      initial = false;
    // Calculate new endpoints
    osx2 = sx * 47 * clockScale + centerX;
    osy2 = sy * 47 * clockScale + centerY;
    omx2 = mx * 40 * clockScale + centerX;
    omy2 = my * 40 * clockScale + centerY;
    ohx2 = hx * 30 * clockScale + centerX;
    ohy2 = hy * 30 * clockScale + centerY;

    // Draw hands
    tft.drawLine(ohx, ohy, centerX, centerY, TFT_WHITE); // hour
    tft.drawLine(omx, omy, centerX, centerY, TFT_WHITE); // minute
    tft.drawLine(osx, osy, centerX, centerY, TFT_RED);   // second

      // Redraw new hand positions, hour and minute hands not erased here to avoid flicker
      tft.drawLine(osx, osy, 65, 65, TFT_BLACK);
      tft.drawLine(ohx, ohy, 65, 65, TFT_WHITE);
      tft.drawLine(omx, omy, 65, 65, TFT_WHITE);
      osx = sx*47+65;    
      osy = sy*47+65;
      tft.drawLine(osx, osy, 65, 65, TFT_RED);

    tft.fillCircle(65, 65, 3, TFT_RED);
    tft.fillCircle(centerX, centerY, 3 * clockScale, TFT_RED);

  }

}
