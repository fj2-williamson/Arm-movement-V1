// Connect the RX pin on the SSC-32U to pin 13 and the TX pin to pin 12
#include <SoftwareSerial.h>

// Initialise the AL5D controller
SoftwareSerial ssc32u(12, 13);
//set an origin for the arm
const int home = 1500;

int savedPosition[6];
const int greenLED = 7;
const int redLED = 8;
//==============================Enter the location==================================================================================
void setup()
{
    // Initialise serial on USB port
    Serial.begin(9600);
    Serial.println("<==== Arm Booting Up ====>");
    pinMode(greenLED, OUTPUT);
    pinMode(redLED, OUTPUT);

//turn both LEDs off
digitalWrite(greenLED, LOW);
digitalWrite(redLED, LOW);

    // Initialise software serial. Pins are (TX(12)/RX(13))
    Serial.println("");
    Serial.println("\tInit software serial interface :: ssc32u @9600...");
    ssc32u.begin(9600);
    ssc32u.listen();
    Serial.println("\tInit completed!");

    // Move motors to origin (home) in one move
    Serial.println("\tMoving arm to Home");
    ssc32u.write("#0P1500 #1P1500 #2P1500 #3P1500 #4P1500 #5P1500\r");
    Serial.println("\tRobot in Home position");
//promt the user to enter coordinates for the arm location
    Serial.println("Enter location values for the arm as:a,b,c,d,e");
    
    Serial.println("");
    Serial.println("< Begin Movement >");
    Serial.println("");
}
//===============================turn LEDs on=========================================
void correctinput(){
        digitalWrite(redLED, LOW);
        digitalWrite(greenLED, HIGH);

        delay(3000);
        digitalWrite(greenLED, LOW);
}

void incorrectinput(){
        digitalWrite(greenLED, LOW);
        digitalWrite(redLED, HIGH);

        delay(3000);
        digitalWrite(redLED, LOW);
}
//==========================================Pick up the ball==========================================================================
void loop()
{
    //make sure you can input the valus
    if (Serial.available()>0){
        String input = Serial.readStringUntil ('\n');
        input.trim();
//input the locations for the arm
        int p0,p1,p2,p3,p4;

        //check for a repeat command
        if (input == "1"){
                correctinput();
                char output[100];

     Serial.println("Picking up ball");
        //currently the balls location is already given, the user could enter this. 
        ssc32u.write("#0P2100 #1P1260 #2P1210 #3P1500 #4P570 #5P1500 T2000\r");
        delay(1000);
        ssc32u.write("#0P2100 #1P1140 #2P1210 #3P1500 #4P570 #5P1500 T1000\r");
        delay(1000);
        ssc32u.write("#0P2100 #1P1140 #2P1210 #3P1500 #4P570 #5P2330 T1000\r");
        delay(2000);
        ssc32u.write("#0P1500 #1P1500 #2P1500 #3P1500 #4P1500 #5P2330 T1000\r");
        delay(1000);

                sprintf(output, "#0P%d #1P%d #2P%d #3P%d #4P%d T1000\r",
                savedPosition[0],
                savedPosition[1],
                savedPosition[2],
                savedPosition[3],
                savedPosition[4]);
                correctinput();

                ssc32u.write(output);
         delay(3000);

//open the gripper to drop the ball
        ssc32u.write("#5P1500 T1000\r");
        delay(1500);

//sends the arm back to its origin
        Serial.println("Returning home:");
        ssc32u.write("#0p1500 #1p1500 #2p1500 #3p1500 #4p1500 #5p1500 T1500\r");

        delay(1500);

        Serial.println("Arm returned home.");
        return;
        
        }
//read the locations and check they're within the arms movement limitations
        if (sscanf(input.c_str(), "%d,%d,%d,%d,%d", &p0,&p1,&p2,&p3,&p4)==5){
            if (p0<500 or p0>2500 or
                p1<500 or p1>2500 or
                p2<500 or p2>2500 or
                p3<500 or p3>2500 or
                p4<500 or p4>2500){
//stops the arm from breaking or doing something unexpected
                    Serial.println("Error: incorrect values");
                    incorrectinput();
                    return;
                }
//saves users entered location
        savedPosition[0]=p0;
        savedPosition[1]=p1;
        savedPosition[2]=p2;
        savedPosition[3]=p3;
        savedPosition[4]=p4;

//picks up ball, ready to move to given location
        char output[100];
        Serial.println("Picking up ball");
        //currently the balls location is already given, the user could enter this. 
        ssc32u.write("#0P2100 #1P1260 #2P1210 #3P1500 #4P570 #5P1500 T2000\r");
        delay(3000);
        ssc32u.write("#0P2100 #1P1140 #2P1210 #3P1500 #4P570 #5P1500 T1000\r");
        delay(1000);
        ssc32u.write("#0P2100 #1P1140 #2P1210 #3P1500 #4P570 #5P2330 T1000\r");
        delay(2000);
        ssc32u.write("#0P1500 #1P1500 #2P1500 #3P1500 #4P1500 #5P2330 T1000\r");

        //outputs the new values to the servos and moves the arm
        sprintf(output,"#0p%d #1p%d #2p%d #3p%d #4p%d #5P2330 T1000\r",p0, p1, p2, p3, p4);
        ssc32u.write(output);

        
//=============================================Drop off the ball==========================================================================================       
//pauses
        delay(3000);

//open the gripper to drop the ball
        ssc32u.write("#5P1500 T1000\r");
        delay(1500);

//sends the arm back to its origin
        Serial.println("Returning home:");
        ssc32u.write("#0p1500 #1p1500 #2p1500 #3p1500 #4p1500 #5p1500 T1500\r");

        delay(1500);

        Serial.println("Arm returned home.");
//loops the function so the user can re-enter values     
        }
        else{
//stops the arm from breaking or doing something unexpected
            Serial.println("Invalid entry, enter 6 values for the arms location");
            incorrectinput();
        }
    }
}

//have the user enter coordinates
//store the users most recent coordinates
//if the user enters '1', repeat those coordinates
//another loop for this case
