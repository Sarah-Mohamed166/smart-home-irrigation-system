/*
 * main.c
 *
 * Created: 5/09/2024 2:29:16 PM
 *  Author: Mohamed Hassan
 */ 

#include <xc.h>

int main(void)
{
    while(1)
    {
        #include <Wire.h>
        #include <LiquidCrystal_I2C.h>
        #include <Keypad.h>

        #define refresh 1000

        LiquidCrystal_I2C lcd(0x27, 16, 2);

        const byte ROWS = 4;
        const byte COLS = 3;
        char keys[ROWS][COLS] = {
	        {'1', '2', '3'},
	        {'4', '5', '6'},
	        {'7', '8', '9'},
	        {'*', '0', '#'}
        };

        byte rowPins[ROWS] = {8, 7, 6, 5};
        byte colPins[COLS] = {4, 3, 2};
        Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

        int soilSensorPin = A0;
        int pumpPin = 10;
        int rainsorPin = A1; // Analog pin for rain moisture sensor
        unsigned long timer = 0;

        int currentFunction = 0; // Global variable to track current function state



        int counter = 0;
        int attempts = 0;
        int max_attempts = 3;

        String mymints;
        int minutes = 0;

        String mysecs;
        int seconds = 0;
        long int total_seconds = 0;
        int secflag = 0;
        int timer_started_flag = 0;


        // Tracks the time since last event fired
        unsigned long previousMillis = 0;
        unsigned long int previoussecs = 0;
        unsigned long int currentsecs = 0;
        unsigned long currentMillis = 0;
        int interval = 1 ; // updated every 1 second
        int tsecs = 0;


        void setup() {
	        lcd.init();
	        lcd.backlight();
	        lcd.clear();
	        Serial.begin(9600);

	        lcd.setCursor(0, 0);
	        lcd.print("Under supervision");
	        lcd.setCursor(0, 1);
	        lcd.print("Dr.Khaled Saada");
	        delay(3000);
	        lcd.clear();

	        lcd.setCursor(0, 0);
	        lcd.print("making by :-");
	        lcd.setCursor(0, 1);
	        lcd.print("eng_mohamed tolba");
	        delay(2000);
	        lcd.clear();
	        lcd.setCursor(0, 0);
	        lcd.print("eng_Alfarkadaa");
	        lcd.setCursor(0, 1);
	        lcd.print("Ahmed");
	        delay(2000);
	        lcd.clear();
	        lcd.print("eng_Sara walid");
	        delay(2000);
	        lcd.clear();
	        // Display initialization animation
	        for (int i = 0; i <= 15; i++) {
		        lcd.setCursor(0, 0);
		        lcd.print("waiting...");
		        lcd.setCursor(i, 1);
		        lcd.print("*");
		        delay(200);
		        lcd.clear();

	        }
	        lcd.print("welcome....");
	        delay (2000);
	        lcd.clear();
	        // Display menu options
	        displayMenu();

	        pinMode(soilSensorPin, INPUT);
	        pinMode(pumpPin, OUTPUT);
	        digitalWrite(pumpPin, HIGH);

        }

        void loop() {
	        char key = keypad.getKey();

	        if (key) {
		        switch (key) {
			        case '1':
			        currentFunction = 1; // Go to sensorReading function
			        break;
			        case '2':
			        currentFunction = 2; // Go to sensorThreshold function
			        break;
			        case '3':
			        currentFunction = 3; // Go to timerFunction function
			        break;
			        case '4':
			        currentFunction = 4; // Go to timerFunction function
			        break;
			        case '0':
			        currentFunction = 0; // Return to main menu
			        break;
			        case '*':
			        currentFunction = 0; // Return to main menu
			        break;
		        }
	        }

	        // Execute the current function based on the state
	        switch (currentFunction) {
		        case 0:
		        displayMenu();
		        break;
		        case 1:
		        sensorReading();
		        break;
		        case 2:
		        sensorThreshold();
		        break;
		        case 4:
		        timerFunction();
		        break;
		        case 3:
		        keypadfunction();
		        break;
	        }
        }

        void displayMenu() {
	        lcd.clear();
	        lcd.setCursor(0, 0);
	        lcd.print("1SensorReading");
	        lcd.setCursor(0, 1);
	        lcd.print("2Threshold");
	        lcd.setCursor(11, 1);
	        lcd.print("3Timer");
	        delay(500);

        }

        void sensorReading() {
	        lcd.clear();
	        char key;
	        while (true) {
		        int soilMoisture = analogRead(soilSensorPin);
		        int rain = analogRead(rainsorPin);
		        int outputrain = map(rain, 0, 1023, 100, 0); // map the 10-bit data to 8-bit data
		        int outputsoil = map(soilMoisture, 0, 1023, 100, 0); // map the 10-bit data to 8-bit data

		        lcd.setCursor(0, 0);
		        lcd.print("Soil :");
		        lcd.print(outputsoil);
		        lcd.print("%");
		        lcd.setCursor(0, 1);
		        lcd.print("rain : ");
		        lcd.print(outputrain);
		        lcd.print("%");

		        Serial.println(soilMoisture);
		        delay(1000);

		        key = keypad.getKey();
		        if (key == '*' ) {
			        currentFunction = 0; // Return to main menu
			        break;
		        }
	        }
        }

        void sensorThreshold() {
	        lcd.clear();
	        lcd.setCursor(0, 0);
	        lcd.print("Enter Threshold:");
	        int threshold = 0;

	        String thresholdStr = "";
	        char key;
	        while (true) {
		        key = keypad.getKey();
		        if (key >= '0' && key <= '9') {
			        thresholdStr += key;
			        lcd.setCursor(0, 1);
			        lcd.print(thresholdStr);
			        } else if (key == '#') {
			        break;
			        } else if (key == '*') {
			        currentFunction = 0; // Return to main menu
			        break;
		        }
	        }

	        threshold = thresholdStr.toInt();

	        lcd.clear();
	        lcd.setCursor(0, 0);
	        lcd.print("Threshold:");
	        lcd.setCursor(0, 1);
	        lcd.print(threshold);
	        delay(2000);

	        while (true) {

		        int soilMoisture = analogRead(soilSensorPin);
		        if (millis() - timer >= refresh) {
			        timer = millis();
			        lcd.setCursor(0, 0);
			        lcd.print("threshold:");
			        lcd.print(threshold);
			        if (soilMoisture < threshold) {
				        lcd.setCursor(0, 1);
				        lcd.print("Pump off");

				        digitalWrite(pumpPin, HIGH); // Turn on the pump
				        } else if (soilMoisture > threshold) {

				        lcd.setCursor(0, 1);
				        lcd.print("Pump on");
				        digitalWrite(pumpPin, LOW); // Turn off the pump

			        }
			        key = keypad.getKey();
			        if (key == '*' ) {
				        currentFunction = 0; // Return to main menu
				        digitalWrite(pumpPin, HIGH); // Ensure pump is off
				        break;
			        }
			        delay(refresh);
			        lcd.clear();
		        }
	        }
        }

        void timerFunction() {
	        lcd.clear();
	        lcd.setCursor(0, 0);
	        lcd.print("Set Time (MM:SS)");

	        // Implement timer functionality here

	        char key;
	        while (true) {
		        key = keypad.getKey();
		        if (key == '*' || key == '0') {
			        currentFunction = 0; // Return to main menu
			        break;
		        }
	        }
        }


        void keypadfunction()
        {
	        lcd.clear();

	        while (1) {

		        char key = keypad.getKey();
		        lcd.setCursor(0, 0);
		        lcd.print("Enter Minutes:");

		        if (key) {
			        Serial.println(key);
			        counter = counter + 1;
			        lcd.setCursor(counter, 1);
			        lcd.print(key);
		        }

		        if (key == '1')
		        {

			        mymints = mymints + 1;
		        }

		        if (key == '2')
		        {

			        mymints = mymints + 2;
		        }

		        if (key == '3')
		        {

			        mymints = mymints + 3;
		        }

		        if (key == '4')
		        {

			        mymints = mymints + 4;
		        }

		        if (key == '5')
		        {

			        mymints = mymints + 5;
		        }

		        if (key == '6')
		        {

			        mymints = mymints + 6;
		        }

		        if (key == '7')
		        {

			        mymints = mymints + 7;
		        }

		        if (key == '8')
		        {

			        mymints = mymints + 8;
		        }

		        if (key == '9')
		        {

			        mymints = mymints + 9;
		        }

		        if (key == '0')
		        {

			        mymints = mymints + 0;
		        }

		        if (key == '*')
		        {

			        counter = 0;
			        mymints = "";
			        minutes = 0;
			        mysecs = "";
			        seconds = 0;
			        secflag = 0;
			        currentFunction = 0; // Return to main menu

			        lcd.clear();
			        lcd.setCursor(0, 0);
			        lcd.print("Enter Minutes:");
		        }


		        if (key == '#')
		        {
			        lcd.clear();
			        minutes = mymints.toInt();
			        Serial.println(minutes);
			        lcd.clear();
			        lcd.print("Minutes: ");
			        lcd.setCursor(0, 1);
			        lcd.print(minutes);
			        mymints = ""; // empty the string
			        delay(2000);
			        lcd.clear();
			        lcd.setCursor(0, 0);
			        lcd.print("Enter Seconds:");
			        counter = 0;
			        secflag = 1;

			        while (secflag == 1)
			        {
				        forSeconds();
			        }
		        }

	        }
        }


        void forSeconds()
        {
	        char key = keypad.getKey();

	        if (key) {
		        Serial.println(key);
		        counter = counter + 1;
		        lcd.setCursor(counter, 1);
		        lcd.print(key);
	        }

	        if (key == '1')
	        {

		        mysecs = mysecs + 1;
	        }

	        if (key == '2')
	        {

		        mysecs = mysecs + 2;
	        }

	        if (key == '3')
	        {

		        mysecs = mysecs + 3;
	        }

	        if (key == '4')
	        {

		        mysecs = mysecs + 4;
	        }

	        if (key == '5')
	        {

		        mysecs = mysecs + 5;
	        }

	        if (key == '6')
	        {

		        mysecs = mysecs + 6;
	        }

	        if (key == '7')
	        {

		        mysecs = mysecs + 7;
	        }

	        if (key == '8')
	        {

		        mysecs = mysecs + 8;
	        }

	        if (key == '9')
	        {

		        mysecs = mysecs + 9;
	        }

	        if (key == '0')
	        {

		        mysecs = mysecs + 0;
	        }

	        if (key == '*')
	        {

		        counter = 0;
		        mymints = "";
		        minutes = 0;
		        mysecs = "";
		        seconds = 0;
		        secflag = 0;
		        currentFunction = 0; // Return to main menu

		        lcd.clear();
		        lcd.setCursor(0, 0);
		        lcd.print("Enter Minutes:");
	        }



	        if (key == '#')
	        {

		        lcd.clear();
		        seconds = mysecs.toInt();
		        Serial.println(seconds);
		        lcd.clear();
		        lcd.setCursor(0, 0);
		        lcd.print("Seconds: ");
		        lcd.setCursor(0, 1);
		        lcd.print(seconds);
		        mysecs = ""; // empty the string
		        delay(2000);
		        lcd.clear();
		        lcd.setCursor(0, 0);

		        lcd.print("Mins      Secs");
		        lcd.setCursor(1, 1);
		        lcd.print(minutes);
		        lcd.setCursor(10, 1);
		        lcd.print(seconds);
		        total_seconds = (minutes * 60) + seconds ;
		        counter = 0;
		        secflag = 0;
		        timer_started_flag = 1;

		        lcd.clear();
		        lcd.print("T Seconds:");
		        lcd.setCursor(11, 0);
		        lcd.print( total_seconds );
		        delay(3000);
		        while ( timer_started_flag == 1)
		        {
			        char key = keypad.getKey();

			        if (key) {
				        Serial.println(key);
				        counter = counter + 1;
				        lcd.setCursor(counter, 1);

			        }

			        if (key == '#')
			        {

				        counter = 0;
				        mymints = "";
				        minutes = 0;
				        mysecs = "";
				        seconds = 0;
				        secflag = 0;
				        total_seconds = 0;
				        timer_started_flag = 0;
				        lcd.clear();
				        lcd.setCursor(0, 0);
				        lcd.print("Enter Minutes:");
			        }

			        //  lcd.clear();
			        lcd.setCursor(0, 0);
			        lcd.print("T Seconds:");
			        lcd.setCursor(11, 0);
			        lcd.print( total_seconds );
			        lcd.setCursor(0, 1);
			        if ( total_seconds > 0)
			        {
				        digitalWrite(pumpPin, LOW);
				        lcd.print("load ON ");
			        }

			        if ( total_seconds <= 0)
			        {
				        total_seconds = 0;
				        digitalWrite(pumpPin, HIGH);
				        lcd.print("load OFF");
			        }

			        currentMillis = millis();
			        currentsecs = currentMillis / 1000;
			        if ((unsigned long)(currentsecs - previoussecs) >= interval) {
				        total_seconds = total_seconds - 1;
				        lcd.clear();
				        previoussecs = currentsecs;
			        }
		        }

	        }
        } 
    }
}