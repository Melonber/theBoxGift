#include "manifest.h"
#include <Adafruit_SH110X.h>

extern Adafruit_SH1106G display;

// ── манифесты ──────────────────────────────────────────────────
static const char* const MANIFESTS[] = {
  "Today luck is\nwaiting for you",
  "Great things are\ncoming your way",
  "The universe is\naligned for you",
  "Your moment is\narriving now",
  "Fortune smiles\non you today",
  "New doors are\nopening for you",
  "Your energy draws\ngood things in",
  "Abundance flows\ntoward you",
  "Trust the path\nyou are on",
  "Something wonderful\nis near you",
  "You are exactly\nwhere you need",
  "The best is yet\nto come for you",

  "Money flows\neasily to you",
  "Your hard work\nwill reward you",
  "Prosperity follows\nyour actions",
  "A financial win\nis close to you",
  "Your future self\nis proud of you",
  "Your dreams are\nbecoming real",
  "Peace enters\nyour home today",
  "Family warmth\nsurrounds you",
  "Love grows stronger\naround you",
  "A happy memory\nis being created",
  "Someone misses\nyour smile today",
  "Your kindness\nreturns to you",
  "Your home fills\nwith harmony",
  "A calm heart\nbrings clear answers",
  "Small steps lead\nto big success",
  "Good news is\nfinding you soon",
  "You are building\na beautiful life",
  "A lucky surprise\nis near you",
  "You deserve rest\nand happiness",
  "The people around\nyou truly care",
  "Your future is\nfull of light",
  "A new opportunity\nis approaching",
  "You are stronger\nthan yesterday",
  "Comfort and peace\nfollow you",
  "You attract caring\nand loyal people",
  "A joyful moment\nawaits you today",
  "Your efforts are\nquietly paying off",
  "Your talents will\nopen new doors",
  "Someone believes\nin you deeply",
  "Your ideas have\nreal value",
  "A peaceful future\nis being built",
  "You are becoming\nwho you dreamed",
  "Your patience will\nbring rewards",
  "Love and stability\nare growing",
  "Your goals are\ncloser than ever",
  "The universe hears\nyour wishes",
  "You are safe,\nloved and valued",
  "A meaningful meeting\nis ahead",
  "Your confidence is\ngrowing beautifully",
  "Your family bond\nbecomes stronger",
  "A fresh start\nis near you",
  "Your life is\nslowly blooming",
  "You inspire people\nwithout noticing",
  "Your smile heals\nmore than you know",
  "A cozy future\nawaits you",
  "Your courage creates\nnew possibilities",
  "Happiness finds you\nin small moments",
  "You are worthy\nof abundance",
  "A warm conversation\nwill comfort you",
  "Your inner peace\nis returning",
  "Better days are\nalready beginning",
  "Your kindness changes\nthe world quietly",
  "You are attracting\nfinancial stability",
  "A loving chapter\nis unfolding",
  "Your future home\nwill feel magical",
  "Your path becomes\nclearer every day",
  "You are not\nwalking alone",
  "The right people\nare coming closer",
  "Your wishes carry\nreal power",
  "A beautiful surprise\nis on its way",
  "Your soul deserves\ngentle things",
  "Success grows from\nyour consistency",
  "You are creating\nlasting happiness"
};

static const uint8_t MANIFEST_COUNT = sizeof(MANIFESTS) / sizeof(MANIFESTS[0]);

// ── вспомогательные функции ────────────────────────────────────
static void drawCenteredText(const char* text, int8_t yOffset = 0) {
  // разбиваем по \n вручную — без String
  char buf[64];
  strncpy(buf, text, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';

  // считаем количество строк
  uint8_t lines = 1;
  for (uint8_t i = 0; buf[i]; i++) {
    if (buf[i] == '\n') lines++;
  }

  int16_t totalH = lines * 9; // 8px высота + 1px gap при textSize=1
  int16_t startY = (64 - totalH) / 2 + yOffset;

  char* ptr = buf;
  char* nl;
  int16_t y = startY;

  while (ptr && *ptr) {
    nl = strchr(ptr, '\n');
    if (nl) *nl = '\0';

    int16_t x = (128 - strlen(ptr) * 6) / 2; // 6px на символ при size=1
    display.setCursor(x, y);
    display.print(ptr);
    y += 10;

    if (nl) ptr = nl + 1;
    else break;
  }
}

static void drawBorder(uint8_t thickness = 1) {
  for (uint8_t i = 0; i < thickness; i++) {
    display.drawRect(i, i, 128 - i * 2, 64 - i * 2, SH110X_WHITE);
  }
}

static void drawStars(uint8_t seed) {
  // детерминированный "случайный" паттерн звёзд по seed
  uint8_t positions[][2] = {
    {10, 8}, {50, 5}, {90, 10}, {118, 6},
    {25, 55}, {70, 58}, {110, 52}, {5, 30},
    {122, 35}, {60, 30}
  };
  uint8_t count = sizeof(positions) / sizeof(positions[0]);
  for (uint8_t i = 0; i < count; i++) {
    uint8_t x = (positions[i][0] + seed * 7) % 120 + 4;
    uint8_t y = (positions[i][1] + seed * 3) % 56 + 4;
    display.drawPixel(x, y, SH110X_WHITE);
    // крестик-звёздочка
    if (x > 1 && x < 126 && y > 1 && y < 62) {
      display.drawPixel(x + 1, y, SH110X_WHITE);
      display.drawPixel(x - 1, y, SH110X_WHITE);
      display.drawPixel(x, y + 1, SH110X_WHITE);
      display.drawPixel(x, y - 1, SH110X_WHITE);
    }
  }
}

// ── анимация появления ─────────────────────────────────────────
void showManifestAnimation() {
  // 1. Вспышка — быстрое мигание
  for (uint8_t i = 0; i < 3; i++) {
    display.clearDisplay();
    display.fillScreen(SH110X_WHITE);
    display.display();
    delay(60);
    display.clearDisplay();
    display.display();
    delay(60);
  }

  // 2. Появление рамки снаружи внутрь
  for (uint8_t i = 0; i < 6; i++) {
    display.clearDisplay();
    display.drawRect(i, i, 128 - i * 2, 64 - i * 2, SH110X_WHITE);
    display.display();
    delay(40);
  }

  // 3. Звёзды появляются волной
  display.clearDisplay();
  drawBorder(2);
  for (uint8_t s = 0; s < 4; s++) {
    drawStars(s);
    display.display();
    delay(80);
  }

  // 4. Текст "Your sign" появляется побуквенно
  display.clearDisplay();
  drawBorder(2);
  drawStars(2);

  const char* title = "* Your Sign *";
  uint8_t len = strlen(title);
  uint8_t startX = (128 - len * 6) / 2;

  for (uint8_t i = 1; i <= len; i++) {
    // перерисовываем фон каждый раз
    display.fillRect(0, 22, 128, 12, SH110X_BLACK);
    char tmp[32];
    strncpy(tmp, title, i);
    tmp[i] = '\0';
    display.setCursor(startX, 26);
    display.setTextColor(SH110X_WHITE);
    display.setTextSize(1);
    display.print(tmp);
    display.display();
    delay(55);
  }

  delay(400);

  // 5. Горизонтальное сканирование (sweep)
  for (uint8_t x = 0; x < 128; x += 4) {
    display.drawFastVLine(x, 2, 60, SH110X_WHITE);
    display.display();
    delay(8);
  }
  delay(150);
}

// ── показать манифест ──────────────────────────────────────────
void showRandomManifest() {
  uint8_t idx = (uint8_t)(millis() % MANIFEST_COUNT);

  display.clearDisplay();
  drawBorder(2);
  drawStars(idx);

  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);

  // заголовок
  const char* header = "- manifest -";
  display.setCursor((128 - strlen(header) * 6) / 2, 4);
  display.print(header);

  // разделитель
  display.drawFastHLine(10, 15, 108, SH110X_WHITE);

  // текст манифеста по центру
  drawCenteredText(MANIFESTS[idx], 4);

  display.display();
}

// ── экран ожидания ─────────────────────────────────────────────
void showIdleScreen() {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);

  drawBorder(1);

  const char* l1 = "object not";
  const char* l2 = "detected";

  display.setCursor((128 - strlen(l1) * 6) / 2, 22);
  display.print(l1);
  display.setCursor((128 - strlen(l2) * 6) / 2, 34);
  display.print(l2);

  // маленькая иконка — пустой ромб по центру снизу
  uint8_t cx = 64, cy = 54;
  display.drawLine(cx, cy - 4, cx + 5, cy, SH110X_WHITE);
  display.drawLine(cx + 5, cy, cx, cy + 4, SH110X_WHITE);
  display.drawLine(cx, cy + 4, cx - 5, cy, SH110X_WHITE);
  display.drawLine(cx - 5, cy, cx, cy - 4, SH110X_WHITE);

  display.display();
}