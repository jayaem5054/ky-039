#define samp_siz 4
#define rise_threshold 4

// Pulse Monitor Test Script
int sensorPin = 0;

void setup() {
  Serial.begin(9600);
}

void loop ()
{
  // --- ตัวแปรสำหรับโค้ดเดิม ---
  float reads[samp_siz], sum;
  long int now, ptr;
  float   last, reader, start;
  float first, second, third, before, print_value;
  bool rising;
  int rise_count;
  int n;
  long int last_beat;

  // --- ตัวแปรที่เพิ่มเข้ามาใหม่ ---
  const int NUM_READINGS = 5;       // <<< เพิ่มเข้ามา: กำหนดจำนวนค่าที่ต้องการหาค่าเฉลี่ย
  float bpmReadings[NUM_READINGS];  // <<< เพิ่มเข้ามา: Array สำหรับเก็บค่า BPM 5 ค่า
  int bpmCount = 0;                 // <<< เพิ่มเข้ามา: ตัวนับจำนวนค่า BPM ที่เก็บได้

  // --- การตั้งค่าเริ่มต้น (เหมือนเดิม) ---
  for (int i = 0; i < samp_siz; i++)
    reads[i] = 0;
  sum = 0;
  ptr = 0;
  
  // ทำให้ตัวแปรมีค่าเริ่มต้นที่เหมาะสม
  first = second = third = 0;
  last_beat = millis();


  while (1)
  {
    // คำนวณค่าเฉลี่ยของเซ็นเซอร์ในช่วง 20 ms (เหมือนเดิม)
    n = 0;
    start = millis();
    reader = 0.;
    do
    {
      reader += analogRead (sensorPin);
      n++;
      now = millis();
    }
    while (now < start + 20);
    reader /= n;

    // Moving average (เหมือนเดิม)
    sum -= reads[ptr];
    sum += reader;
    reads[ptr] = reader;
    last = sum / samp_siz;

    // ตรวจจับจังหวะการเต้นของหัวใจ (เหมือนเดิม)
    if (last > before)
    {
      rise_count++;
      if (!rising && rise_count > rise_threshold)
      {
        rising = true;
        first = millis() - last_beat;
        last_beat = millis();

        // คำนวณ BPM แบบถ่วงน้ำหนัก (เหมือนเดิม)
        // ตรวจสอบให้แน่ใจว่า second และ third ไม่ใช่ 0 ในรอบแรกๆ เพื่อไม่ให้หารด้วยศูนย์
        if (second > 0 && third > 0) {
            print_value = 60000. / (0.4 * first + 0.3 * second + 0.3 * third);
            
            // --- ส่วนที่เปลี่ยนแปลง: เก็บค่าแทนการพิมพ์ทันที ---
            bpmReadings[bpmCount] = print_value; // <<< เปลี่ยน: เก็บค่า BPM ลงใน array
            bpmCount++;                          // <<< เพิ่มเข้ามา: เพิ่มค่าตัวนับ

            // --- ตรวจสอบว่าเก็บครบ 5 ค่าแล้วหรือยัง ---
            if (bpmCount >= NUM_READINGS) {      // <<< เพิ่มเข้ามา: ถ้าครบ 5 ค่า
              float bpmSum = 0;
              for (int i = 0; i < NUM_READINGS; i++) {
                bpmSum += bpmReadings[i]; // นำค่าทั้งหมดใน array มารวมกัน
              }
              float averageBpm = bpmSum / NUM_READINGS; // คำนวณค่าเฉลี่ย

              Serial.print("Average BPM (of 5 readings): ");
              Serial.println(averageBpm); // พิมพ์ค่าเฉลี่ยที่ได้

              bpmCount = 0; // รีเซ็ตตัวนับเพื่อเริ่มเก็บชุดใหม่
            }
        }
        
        // อัปเดตค่า beat time (เหมือนเดิม)
        third = second;
        second = first;
      }
    }
    else
    {
      rising = false;
      rise_count = 0;
    }
    before = last;

    ptr++;
    ptr %= samp_siz;
  }
}