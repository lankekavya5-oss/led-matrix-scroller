// LED Matrix Scroller - MAX7219 8x8, own SPI send function (no display library)
const int DIN_PIN = 11;
const int CS_PIN  = 10;
const int CLK_PIN = 13;

// MAX7219 register map
const uint8_t REG_DIGIT0      = 0x01; // rows: 0x01 to 0x08
const uint8_t REG_DECODE_MODE = 0x09;
const uint8_t REG_INTENSITY   = 0x0A;
const uint8_t REG_SCAN_LIMIT  = 0x0B;
const uint8_t REG_SHUTDOWN    = 0x0C;
const uint8_t REG_DISPLAYTEST = 0x0F;

uint8_t rowData[8] = {0};

// Own SPI send function: 8-bit register address + 8-bit data
void writeRegister(uint8_t reg, uint8_t data) {
  digitalWrite(CS_PIN, LOW);
  shiftOut(DIN_PIN, CLK_PIN, MSBFIRST, reg);
  shiftOut(DIN_PIN, CLK_PIN, MSBFIRST, data);
  digitalWrite(CS_PIN, HIGH);
}

void clearDisplay() {
  for (uint8_t r = 0; r < 8; r++) {
    rowData[r] = 0x00;
    writeRegister(REG_DIGIT0 + r, 0x00);
  }
}

// Light one pixel (row 0-7, col 0-7)
void setPixel(uint8_t row, uint8_t col, bool on) {
  if (on) rowData[row] |= (1 << (7 - col));
  else    rowData[row] &= ~(1 << (7 - col));
  writeRegister(REG_DIGIT0 + row, rowData[row]);
}

// Light a full row
void setRow(uint8_t row, uint8_t pattern) {
  rowData[row] = pattern;
  writeRegister(REG_DIGIT0 + row, pattern);
}

void setup() {
  pinMode(DIN_PIN, OUTPUT);
  pinMode(CS_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  // Initialize MAX7219 registers
  writeRegister(REG_DISPLAYTEST, 0x00); // Display test off
  writeRegister(REG_SHUTDOWN, 0x01);    // Exit shutdown mode
  writeRegister(REG_SCAN_LIMIT, 0x07);  // Scan limit: all 8 rows
  writeRegister(REG_DECODE_MODE, 0x00); // No decode mode
  writeRegister(REG_INTENSITY, 0x08);   // Medium brightness
  clearDisplay();
}

void loop() {
  // Test 1: single pixels (diagonal)
  clearDisplay();
  for (uint8_t i = 0; i < 8; i++) {
    setPixel(i, i, true);
    delay(200);
  }
  delay(500);

  // Test 2: full rows
  clearDisplay();
  for (uint8_t r = 0; r < 8; r++) {
    setRow(r, 0xFF);
    delay(200);
  }
  delay(500);

  // Test 3: pattern (your original X shape)
  clearDisplay();
  setRow(0, 0x81);
  setRow(1, 0x42);
  setRow(2, 0x24);
  setRow(3, 0x18);
  delay(1500);
}