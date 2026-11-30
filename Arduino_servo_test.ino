// Connect the RX pin on the SSC-32U to pin 13 and the TX pin to pin 12
#include <SoftwareSerial.h>

// Initialise the AL5D controller
SoftwareSerial ssc32u(12, 13);

//==============================Enter the location==================================================================================
void setup()
{
    // Initialise serial on USB port
    Serial.begin(9600);
    Serial.println("<==== Arm Booting Up ====>");

    // Initialise software serial
    Serial.println("");
    Serial.println("\tInit software serial interface :: ssc32u @9600...");
    ssc32u.begin(9600);
    ssc32u.listen();
    Serial.println("\tInit completed!");

    Serial.println("\tTesting arm movement");
    ssc32u.write("#0P1800 #1P1800 #2P1800 #3P1800 #4P1800 #5P2000\r");
    
//promt the user to enter coordinates for the arm location
    Serial.println("Enter location values for the arm as:a,b,c,d,e,f");
    
    Serial.println("");
    Serial.println("< Begin Movement >");
    Serial.println("");
}
//==========================================Move the arm==========================================================================
void loop()
{
    //make sure you can input the valus
    if (Serial.available()>0){
        String input = Serial.readStringUntil ('\n');
        input.trim();

//read the locations and check they're within the arms movement limitations
        if (sscanf(input.c_str(), "%d,%d,%d,%d,%d,%d", &p0,&p1,&p2,&p3,&p4,&p5)==6){

        //outputs the new values to the servos and moves the arm
        char output[100];
        sprintf(output,"#0p%d #1p%d #2p%d #3p%d #4p%d #5p%d T1000\r",p0, p1, p2, p3, p4, p5);
        ssc32u.write(output);
        
//=============================================Return to origin==========================================================================================       
//pauses
        delay(3000);
        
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
        }
    }
}
