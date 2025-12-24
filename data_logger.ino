
 //***************************************************************************************/ 

/* Include statements for required libraries *******************************************/
#include <SPI.h>      // This is the SPI library for communication with the SD card
#include <SD.h>       // SD library for writing/reading files on the SD card

/* SD Card & Files *********************************************************************/
#define CS 10                 // SPI chip select pin
#define MOSI 11               // SPI master out, slave in pin
#define MISO 12               // SPI master in, slave out pin
#define CLK 13                // SPI clock pin
File myFile;                  // File object
char fileName[21] = "GPS0.csv"; // Name of file to be created on SD card

/* Other global variables **************************************************************/

double m =-0.25;
double yintercept = 90;

int count = 20;
int maxWrites = 20;

String  Fdata;
float Temp ;

int fileNumber=0, writeCount; 

String file_header1= "Capstone experiment at Grambling State university./n the labels for the colulmn is as follows:";
String file_header2= " Temperature ";

void setup() {

  /* Start communications with peripherals *********************************************/
  Serial.begin(9600);                             // Communicate with Serial Monitor

  Serial.println("Initializing SD card...");
  
  Serial.println("Initialization successful!");   // If initialization successful, print it


myFile = SD.open(fileName, FILE_WRITE);

Serial.println("There following file was oppened: " +String(fileName));  //continue to loop if file opened
  myFile.println(file_header1);
  myFile.println(file_header2); //add header to file

}

void loop() { 

Temp=getTemperature(); //get temperature data from function

Fdata = String(Temp);
       
        myFile.println(Fdata); //Write Fdata to file
        myFile.flush();
        writeCount++;


// Check if a new SD file should be created
    if (count == maxWrites) {
      count = 0;                                // Reset count
      myFile.close();                           // Close any open file
      myFile = SD.open(fileName, FILE_WRITE);   // Open file
      Serial.print("File created: ");           
      Serial.println(fileName);
      fileName[3] += 1;    
      
          // Increment count and print to Serial Monitor
    count ++;
    Serial.println("Count is: " + String(count));
      
      
                           // Make new filename 
    }

}



float getTemperature(){

double m =-0.25;
double yintercept = 90;

return (   ( (analogRead(A0))*m  ) +  yintercept       ); //Return the result of the line equation mx+c


} 

