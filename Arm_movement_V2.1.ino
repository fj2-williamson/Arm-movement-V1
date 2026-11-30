// Connect the RX pin on the SSC-32U to pin 13 and the TX pin to pin 12
#include <SoftwareSerial.h>

// Initialise the AL5D controller
SoftwareSerial ssc32u(12, 13);
//set an origin for the arm
const int home = 1500;

void setup()
{
    // Initialise serial on USB port
    Serial.begin(9600);
    Serial.println("<==== Arm Booting Up ====>");

    // Initialise software serial. Pins are (TX(12)/RX(13))
    Serial.println("");
    Serial.println("\tInit software serial interface :: ssc32u @9600...");
    ssc32u.begin(9600);
    ssc32u.listen();
    Serial.println("\tInit completed!");

    // Move motors to origin (home) in one move
    Serial.println("\tMoving arm to Home (#0P1500 #1P1500 #2P1500 #3P1500 #4P1500 #5P1500\\r)");
    ssc32u.write("#0P1500 #1P1500 #2P1500 #3P1500 #4P1500 #5P1500\r");
    Serial.println("\tRobot in Home position");
//promt the user to enter coordinates for the arm location
    Serial.println("Enter location values for the arm as:a,b,c,d,e,f");
    Serial.println("Or enter 1,2 or 3 to repeat a saved location");
    
    Serial.println("");
    Serial.println("< Begin Movement >");
    Serial.println("");
}

//function for the user to save their command
//store user inputs
const int NumberOfSaves = 3;
const int NumberOfServos = 6;

int positions[NumberOfSaves][NumberOfServos];
int count = 0;

//allow the user to choose the saved command
int choice;

void moveToPosition(int selectedCommand){
        char output[100];
        sprintf(output,"#0P%d #1P%d #2P%d #3P%d #4P%d #5P%d T2000\r",
        positions[selectedCommand][0],
        positions[selectedCommand][1],
        positions[selectedCommand][2],
        positions[selectedCommand][3],
        positions[selectedCommand][4],
        positions[selectedCommand][5]);
        ssc32u.write(output);
}

void loop()
{
    //make sure you can input the valus
    if (Serial.available()>0){
        String input = Serial.readStringUntil ('\n');
        input.trim();
//input the locations for the arm
        int p0,p1,p2,p3,p4,p5;
        int choice;
//read the locations and check they're within the arms movement limitations
        if (sscanf(input.c_str(), "%d,%d,%d,%d,%d,%d", &p0,&p1,&p2,&p3,&p4,&p5)==6){
            if (p0<500 or p0>2500 or
                p1<500 or p1>2500 or
                p2<500 or p2>2500 or
                p3<500 or p3>2500 or
                p4<500 or p4>2500 or
                p5<500 or p5>2500){
//stops the arm from breaking or doing something unexpected
                    Serial.println("Error: incorrect values");
                    return;
                }
                if(count<NumberOfSaves){
                positions[count][0]=p0;
                positions[count][1]=p1;
                positions[count][2]=p2;
                positions[count][3]=p3;
                positions[count][4]=p4;
                positions[count][5]=p5;
                count++;}else{
                        Serial.println("All save slots are taken");
                        return;
                }

//picks up ball, ready to move to given location
        Serial.println("Picking up ball");
        //currently the balls location is already given, the user could enter this. 
        ssc32u.write("#0P1000 #1P1000 #2P1000 #3P1000 #4P1000 #5P1000 T2000\r");
        delay(2000);
        //close the grippers to pick up the ball
        ssc32u.write("#5P2500 T1000\r");
        delay(2000);

        //outputs the new values to the servos and moves the arm
        char output[100];
        sprintf(output,"#0P%d #1P%d #2P%d #3P%d #4P%d #5P%d T1000\r",p0, p1, p2, p3, p4, p5);
        ssc32u.write(output);
        
//pauses
        delay(3000);

//open the gripper to drop the ball
        ssc32u.write("#5P1000 T1000\r");
        delay(1500);

//sends the arm back to its origin
        Serial.println("Returning home:");
        ssc32u.write("#0P1500 #1P1500 #2P1500 #3P1500 #4P1500 #5P1500 T1500\r");

        delay(1500);

        Serial.println("Arm returned home.");
//loops the function so the user can re-enter values     
        }Serial.println("Invalid entry, enter locaiton using 6 numbers");
        }
    }
}
