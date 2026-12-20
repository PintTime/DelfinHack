#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;

public:
  LGFX(void) {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.pin_sclk = 11;
      cfg.pin_mosi = 9;
      cfg.pin_miso = 10;
      cfg.pin_dc = 13;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs = 41;
      cfg.pin_rst = 40;
      cfg.panel_width = 170;
      cfg.panel_height = 320;
      cfg.offset_x = 35;
      cfg.offset_y = 0;
      cfg.invert = true;
      _panel_instance.config(cfg);
    }
    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = 21;
      cfg.freq = 44100;
      cfg.pwm_channel = 7;
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }
    setPanel(&_panel_instance);
  }
};

LGFX lcd;

void setup() {
  pinMode(15, OUTPUT);
  digitalWrite(15, HIGH);

  lcd.init();
  lcd.setRotation(1);
  lcd.setBrightness(200);
  lcd.fillScreen(TFT_BLACK);

  lcd.drawRect(2, 2, 316, 166, TFT_GREEN);
  lcd.setTextColor(TFT_GREEN, TFT_BLACK);
  lcd.setTextSize(3);
  lcd.setCursor(35, 30);
  lcd.println("DelfinHack OS");

  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.setTextSize(2);
  lcd.setCursor(45, 85);
  lcd.println("Status: ONLINE");
  lcd.setCursor(45, 115);
  lcd.println("Device: T-Embed");
}

void loop() {
  lcd.fillCircle(295, 25, 6, TFT_GREEN);
  delay(500);
  lcd.fillCircle(295, 25, 6, TFT_BLACK);
  delay(500);
}

