// @knzet 2025

#include <pocketmage.h>

static constexpr const char* TAG = "MAIN";

static int paragraphIndex = 0;
static bool einkNeedsRedraw = true;

static const char* paragraphs[] = {
  "Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
  "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.",

  "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris "
  "nisi ut aliquip ex ea commodo consequat.",

  "Duis aute irure dolor in reprehenderit in voluptate velit esse "
  "cillum dolore eu fugiat nulla pariatur.",

  "Excepteur sint occaecat cupidatat non proident, sunt in culpa "
  "qui officia deserunt mollit anim id est laborum."
};

static const int PARAGRAPH_COUNT =
  sizeof(paragraphs) / sizeof(paragraphs[0]);

// ADD PROCESS/KEYBOARD APP SCRIPTS HERE
void processKB() {
  char key = KB().updateKeypress();

  if (key == 21) {
    // right arrow
    if (paragraphIndex < PARAGRAPH_COUNT - 1) {
      paragraphIndex++;
      einkNeedsRedraw = true;
    }
  }
  else if (key == 19) {
    // left arrow
    if (paragraphIndex > 0) {
      paragraphIndex--;
      einkNeedsRedraw = true;
    }
  }
  else if (key == 20) {
    // select
    rebootToPocketMage();
  }
}

void applicationEinkHandler() {
  if (!einkNeedsRedraw) return;
  einkNeedsRedraw = false;

  display.setRotation(3);
  display.setFullWindow();
  display.setTextColor(GxEPD_BLACK);

  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    display.setTextSize(1);
    display.setCursor(10, 20);
    display.print(paragraphs[paragraphIndex]);

  } while (display.nextPage());
}

/////////////////////////////////////////////////////////////
// SETUP
void setup() {
  PocketMage_INIT();
  OLED().oledWord("Hello World");
}

void loop() {
  // Check battery
  pocketmage::power::updateBattState();

  // Run KB loop
  processKB();

  // Yield to watchdog
  vTaskDelay(50 / portTICK_PERIOD_MS);
  yield();
}

// migrated from einkFunc.cpp
void einkHandler(void* parameter) {
  vTaskDelay(pdMS_TO_TICKS(250));
  for (;;) {
    applicationEinkHandler();
    vTaskDelay(pdMS_TO_TICKS(50));
    yield();
  }
}
