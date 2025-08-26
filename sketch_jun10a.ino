#include <Keypad.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

void setup() {
    Serial.begin(9600);
    ss.begin(9600);

}

const int ROW_NUM = 4; // ארבע שורות
const int COLUMN_NUM = 4; // ארבע עמודות
TinyGPSPlus gps;
SoftwareSerial ss(4, 3); // RX, TX
// הגדרות לקודן
char keys[ROW_NUM][COLUMN_NUM] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

byte pin_rows[ROW_NUM] = {9, 8, 7, 6}; // מחובר לפינים של שורות הקודן
byte pin_column[COLUMN_NUM] = {5, 4, 3, 2}; // מחובר לפינים של עמודות הקודן

Keypad keypad = Keypad(makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM);
int flag=0; 
void loop() {
 Locker();

//באפליקציה ובזמזם של הלקוח אם הוא מזהה תנועה אז -תפעיל אזעקה

//בנפרד
//פונקציה שקורית רק שמזמנים אותה מלקוח


    
}


//צד לקוח
// // קוד לשליחת בקשה ל-Google Maps API
// String origin = "latitude1,longitude1"; // קואורדינטות המיקום שלך
// String destination = "latitude2,longitude2"; // קואורדינטות הרכיב
// String apiKey = "YOUR_API_KEY"; // מפתח ה-API שלך

// String url = "https://maps.googleapis.com/maps/api/directions/json?origin=" + origin + "&destination=" + destination + "&key=" + apiKey;

//GPS פונקצית  
void GPS(){

//תחזיר נווט ומיקו כרגע
while (ss.available() > 0) {
        gps.encode(ss.read());
        if (gps.location.isUpdated()) {
            double latitude = gps.location.lat();
            double longitude = gps.location.lng();
          
            // שלח את הקואורדינטות לאפליקציה
        }
    }
}


void Locker(){
       char key = keypad.getKey(); // קריאה למפתח שנלחץ
    if (key == 6) {
        flag+=1;
        Serial.println(key); // הדפסת המפתח שנלחץ
    }
    
    key = keypad.getKey(); // קריאה למפתח שנלחץ
    if (key == 1) {
        flag+=1;
        Serial.println(key); // הדפסת המפתח שנלחץ
    }
    key = keypad.getKey(); // קריאה למפתח שנלחץ
    if (key == 6) {
        flag+=1;
        Serial.println(key); // הדפסת המפתח שנלחץ
    }
    if(flag==3){
      //זימון פונקציה שמזיזה את המנוע

    }
}

