
/*

Instructions:

-first make sure the arduino ESC overseer sketch is running on the arduino - and make sure its
boolean named flashNewHexToESC is set to true - this will cause it to do a bootloader handshake
with the ESC on pin 51 (for now, we can alter it to use other pins later) and it will then await
us to send the .hex file in small pieces at a time to it and it will forward them onto the ESC
in small peices at a time until the whole .hex file is on the ESC ready to go...





index

our to do list section
variables declarations section





nextSection                 our to do list section

    ------to do------
    
    
    
    
    
    
*/





#define _WIN32_WINNT 0x0500            //tells the compiler that this is windows2000 or higher... by telling the compiler this, we gain access to the GetConsoleWindow(); command!  This is a necessary command for being able to get the handle of the console window... once we have the handle of the window, we can tell it to do things.. like dissapear for a while! lol 
                                         //also note that this command MUST be written in BEFORE #include <windows.h>...
#include <iostream>
#include <windows.h>
#include <iomanip>
#include <time.h>  //allows getting system time
#include <math.h>  //allows use of sqrt() function...
#include <graphics.h>      //the header we need to use for creating of windows using borland's winBGlm library...
#include <fstream>    // must include this header in order to access files
#include <lm.h>  //must include this header for clipboard stuff

using namespace std;  








bool keepGoing = true;
bool openArduinoComPort = false;
bool askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = false;
bool openingArduinoComPortCompleted = false;
HANDLE arduinoComPortHandle = INVALID_HANDLE_VALUE;
bool arduinoComPortOpenedSuccessfully = false;
DWORD arduinoComPortOpeningError = 0;
string arduinoComPortName;
DCB arduinoSerialSettings;
DWORD arduinoBaudRateSettingError = 0;
DWORD numberOfBytesSentToArduino = 0;
bool sendingTextMessageToArduinoSuccessful = false;
bool checkingArduinoReceiveBufferSuccessful = false;
COMSTAT arduinoComPortStatus;
DWORD arduinoComPortErrors = 0;
DWORD numberOfBytesWaitingInArduinoReceiveBuffer = 0;
char receivedArduinoResponse[2000];
DWORD sizeOfReceiveBuffer = 2000;
DWORD numberOfBytesActuallyReceivedFromArduino = 0;
bool readingArduinoResponseSuccessful = false;
int receivedArduinoResponsePosition = 0;
int positionOfFirstNewlineInArduinoResponse = 0;
char completedArduinoMessage[2000];
int completedArduinoMessageLength = 0;
int remainingArduinoResponseLength = 0;
int positionAfterFirstNewlineInArduinoResponse = 0;
ifstream hexFile;
long hexFileSizeInBytes = 0;
const int hexFilePacketSize = 32;
char hexFilePacket[32];
string hexFilePacketString;
int numberOfBytesReadFromHexFile = 0;
long totalNumberOfHexFileBytesRead = 0;
bool readingHexFilePacketSuccessful = false;
DWORD numberOfBytesSentToArduinoInHexPacket = 0;
bool sendingHexFilePacketToArduinoSuccessful = false;
COMMTIMEOUTS arduinoComPortTimeouts;
string arduinoComPortNumberString;
bool setBaudRateForUsbCommunicationWithArduino = false;
bool askingArduinoIfHeIsReadyForHexWaitingForSettingBaudRateForUsb = false;
bool closingArduinoComPortSuccessful = false;
bool comStateGrabbingSuccessful = false;
bool settingBaudRateSuccessful = false;
bool insertNewCommState = false;
bool settingBaudRateWaitingForInsertingNewCommState = false;
bool settingBaudRateCompleted = false;
bool insertingNewCommStateCompleted = false;
bool enableArduinoComPortTimeouts = false;
bool askingArduinoIfHeIsReadyForHexWaitingForEnablingComPortTimeouts = false;
bool settingCommTimeoutsSuccessful = false;
bool enablingComPortTimeoutsCompleted = false;
string textToSendArduino;
bool sendTextMessageToArduino = false;
bool askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = false;
bool sendingTextMessageToArduinoCompleted = false;
bool readArduinoResponseConfirmingHeIsReady = false;
bool askingArduinoIfHeIsReadyForHexWaitingForHisResponseConfirmingHeIsReady = false;
bool checkHowManyBytesArduinoHasWaitingInComPort = false;
bool readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = false;
bool seeingHowManyBytesAreWaitingInComPortCompleted = false;
bool readInTheArduinoResponseBytes = false;
bool readingArduinoResponseConfirmingHeIsReadyWaitingForReadingInTheResponseBytes = false;
bool arduinoIsReadyForHex = false;
bool seeingIfArduinoIsReadyCompleted = false;
int numberOfBytesWeHaveRoomForInReceiveBuffer = 0;
bool weHaveRoomForBytes = false;
bool readingInResponseBytesCompleted = false;
bool seeIfArduinoResponseContainsNewline = false;
bool readingArduinoResponseConfirmingHeIsReadyForHexWaitingToSeeIfArduinoResponseContainsNewline = false;
bool arduinoResponseContainsNewline = false;
int countNum = 0;
bool checkingResponseForNewlineCompleted = false;
bool grabArduinoMessageFromResponseUpToNewlineCharacter = false;
bool readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter = false;
string completedArduinoMessageString;
bool grabbingArduinoResponseUpToNewlineCharacterCompleted = false;
bool sendHexFileToArduino = false;
bool flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = false;
bool attemptToOpenHexFile = false;
bool flashingEscFirmwareWaitingForAttemptToOpenHexFile = false;
bool openingHexFileSuccessful = false;
bool attemptToOpenHexFileCompleted = false;
bool grabSizeOfHexFileInBytes = false;
bool flashingEscFirmwareWaitingForGrabbingSizeOfHexFileInBytes = false;
bool grabbingSizeOfHexFileInBytesCompleted = false;
bool lastHexFilePacket = false;
bool readHexFilePacket = false;
bool flashingEscFirmwareWaitingForReadingHexFilePacket = false;
bool readingHexFilePacketCompleted = false;
bool writeTheHexPacketFileIntoComPort = false;
bool flashingEscFirmwareWaitingForWritingHexPacketFileIntoComPort = false;
bool sendingHexFileToArduinoCompleted = false;
bool writingHexFileToComPortCompleted = false;
bool grabVerificationResponseFromArduinoThatPacketWasReceived = false;
bool flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = false;
bool readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = false;
bool readingArduinoPacketReceivedResponseWaitingForReadingInTheResponseBytes = false;
bool readingArduinoPacketReceivedResponseWaitingToSeeIfArduinoResponseContainsNewline = false;
bool readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter = false;
bool arduinoIsReadyForNextPacketChunkOfHex = false;
bool verificationResponseCheckCompleted = false;
bool checkingRemainingArduinoResponseForAnotherNewline = false;
int failuresToConfirmReceiptOfHexPacketCount = 0;
int failuresToFindUsbResponse = 0;
int hexFilePaddingPosition = 0;
int numberOfBytesToSendToArduinoInHexPacket = 0;
int readyForHexRetryCounter = 0;










bool askArduinoIfHeIsReadyForHex = true;
string hexFileLocationString = "F:\\desktop\\websites\\artbyrobot\\microcontroller code\\ESC_code_for_robot.hex";
int arduinoComPortNumber = 5;








int main()
{
    
    
    while (keepGoing == true)
    {
        
        
        if (askArduinoIfHeIsReadyForHex == true)
        {
            askArduinoIfHeIsReadyForHex = false;
            
            
            cout << "initiating sending .hex file to arduino for flashing the ESC\n";
            
            
            openArduinoComPort = true;
            
            askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;                                
        }
        
        
        
        
        
        
        
        if (openArduinoComPort == true)
        {
            openArduinoComPort = false;
            
            
            stringstream arduinoComPortNumberSS;
            arduinoComPortNumberSS << arduinoComPortNumber;
            arduinoComPortNumberString = arduinoComPortNumberSS.str();
            
            arduinoComPortName = "\\\\.\\COM" + arduinoComPortNumberString;

            arduinoComPortHandle = CreateFileA(arduinoComPortName.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            
            if (arduinoComPortHandle != INVALID_HANDLE_VALUE)
            {
                arduinoComPortOpenedSuccessfully = true;
                arduinoComPortOpeningError = 0;
        
                cout << "Successfully opened COM" << arduinoComPortNumber << endl;
            }
            else
            {
                arduinoComPortOpenedSuccessfully = false;
                arduinoComPortOpeningError = GetLastError();
        
                cout << "Failed to open COM" << arduinoComPortNumber << ". Windows error: " << arduinoComPortOpeningError << endl;
            }    
            
            
            openingArduinoComPortCompleted = true;                    
        }
        
        
        
        
        
        
        
        if (askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort == true && openingArduinoComPortCompleted == true)
        {
            askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = false;
            
            openingArduinoComPortCompleted = false;
            
            
            
            if (arduinoComPortOpenedSuccessfully == true)
            {
                setBaudRateForUsbCommunicationWithArduino = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForSettingBaudRateForUsb = true;                                   
            } 
            
            if (arduinoComPortOpenedSuccessfully == false)
            {
                cout << "attempting to open com port again - if arduino has tools > serial monitor\n";
                cout << "running, that might be already claiming our com port so close that to free\n";
                cout << "up the com port for this flashing process to work\n";
                
                Sleep(1000);
                
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                
                openArduinoComPort = true;
            
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;                                        
            }                                                          
        }
        
        
        
        
        
        
        
        if (setBaudRateForUsbCommunicationWithArduino == true)
        {
            setBaudRateForUsbCommunicationWithArduino = false;
            
            
            comStateGrabbingSuccessful = false;
            settingBaudRateSuccessful = false;
            
            
            arduinoSerialSettings.DCBlength = sizeof(DCB);
            
            comStateGrabbingSuccessful = GetCommState(arduinoComPortHandle, &arduinoSerialSettings);
        
            if (comStateGrabbingSuccessful == true)
            {
                arduinoSerialSettings.BaudRate = CBR_115200;
                arduinoSerialSettings.ByteSize = 8;
                arduinoSerialSettings.Parity = NOPARITY;
                arduinoSerialSettings.StopBits = ONESTOPBIT;
        
                insertNewCommState = true;
                
                settingBaudRateWaitingForInsertingNewCommState = true;
            }
        
            if (comStateGrabbingSuccessful == false)
            {
                settingBaudRateSuccessful = false;
                
                arduinoBaudRateSettingError = GetLastError();
                cout << "Failed to retrieve COM settings. Windows error: " << arduinoBaudRateSettingError << endl;
            }
        
            settingBaudRateCompleted = true;                                      
        }
        
        
        
        
        
        
        
        if (insertNewCommState == true)
        {
            insertNewCommState = false;
            
            
            settingBaudRateSuccessful = SetCommState(arduinoComPortHandle, &arduinoSerialSettings);
            
            
            insertingNewCommStateCompleted = true;                     
        }
        
        
        
        
        
        
        
        if (settingBaudRateWaitingForInsertingNewCommState == true && insertingNewCommStateCompleted == true)
        {
            settingBaudRateWaitingForInsertingNewCommState = false;
            
            insertingNewCommStateCompleted = false;
            
            
            
            if (settingBaudRateSuccessful == true)
            {
                cout << "USB serial communication configured to 115200 baud, 8N1." << endl;
            }
    
            if (settingBaudRateSuccessful == false)
            {
                arduinoBaudRateSettingError = GetLastError();
                cout << "Failed to set baud rate. Windows error: " << arduinoBaudRateSettingError << endl;
            }   
            
            
            settingBaudRateCompleted = true;                                                  
        }
        
        
        
        
        
        
        
        if (askingArduinoIfHeIsReadyForHexWaitingForSettingBaudRateForUsb == true && settingBaudRateCompleted == true)
        {
            askingArduinoIfHeIsReadyForHexWaitingForSettingBaudRateForUsb = false;
            
            settingBaudRateCompleted = false;
            
            
            
            
            if (settingBaudRateSuccessful == true)
            {
                enableArduinoComPortTimeouts = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForEnablingComPortTimeouts = true;                               
            }
            
            if (settingBaudRateSuccessful == false)
            {
                cout << "attempting to open com port again - if arduino has tools > serial monitor\n";
                cout << "running, that might be already claiming our com port so close that to free\n";
                cout << "up the com port for this flashing process to work\n";
                
                Sleep(1000);
                
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                openArduinoComPort = true;
            
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;                                 
            }                                                                 
        }
        
        
        
        
        
        
        
        if (enableArduinoComPortTimeouts == true)
        {
            enableArduinoComPortTimeouts = false;
            
            
            
            arduinoComPortTimeouts.ReadIntervalTimeout = MAXDWORD;
            arduinoComPortTimeouts.ReadTotalTimeoutMultiplier = 0;
            arduinoComPortTimeouts.ReadTotalTimeoutConstant = 0;
            
            
            
            settingCommTimeoutsSuccessful = SetCommTimeouts(arduinoComPortHandle, &arduinoComPortTimeouts);
            
            
            
            enablingComPortTimeoutsCompleted = true;                               
        }
        
        
        
        
        
        
        
        if (askingArduinoIfHeIsReadyForHexWaitingForEnablingComPortTimeouts == true && enablingComPortTimeoutsCompleted == true)
        {
            askingArduinoIfHeIsReadyForHexWaitingForEnablingComPortTimeouts = false;
            
            enablingComPortTimeoutsCompleted = false;
            
            
            if (settingCommTimeoutsSuccessful == true)
            {
                textToSendArduino = "Ready for Hex?\n";
                
                sendTextMessageToArduino = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = true;                                   
            } 
            
            if (settingCommTimeoutsSuccessful == false)
            {
                cout << "setting arduion comm port timeouts settings was a failure - \n"; 
                cout << "attempting to open com port again - if arduino has tools > serial monitor\n";
                cout << "running, that might be already claiming our com port so close that to free\n";
                cout << "up the com port for this flashing process to work\n";
                
                Sleep(1000);
                
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                openArduinoComPort = true;
            
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;                                      
            }                                                                 
        }
        
        
        
        
        
        
        
        if (sendTextMessageToArduino == true)
        {
            sendTextMessageToArduino = false;
            
            
            numberOfBytesSentToArduino = 0;

            sendingTextMessageToArduinoSuccessful = WriteFile(arduinoComPortHandle, textToSendArduino.c_str(), textToSendArduino.length(), &numberOfBytesSentToArduino, NULL);
        
            
        
            sendingTextMessageToArduinoCompleted = true;                             
        }
        
        
        
        
        
        
        
        if (askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino == true && sendingTextMessageToArduinoCompleted == true)
        {
            askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = false;
            
            sendingTextMessageToArduinoCompleted = false;
            
            
            if (sendingTextMessageToArduinoSuccessful == true)
            {
                cout << "Successfully sent message to Arduino: " << textToSendArduino;
                cout << "Bytes sent: " << numberOfBytesSentToArduino << endl;
                
                
                readArduinoResponseConfirmingHeIsReady = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForHisResponseConfirmingHeIsReady = true;
            }
        
            if (sendingTextMessageToArduinoSuccessful == false)
            {
                cout << "Failed to send message to Arduino. Windows error: " << GetLastError() << endl;
                
                
                cout << "attempting to open com port again - if arduino has tools > serial monitor\n";
                cout << "running, that might be already claiming our com port so close that to free\n";
                cout << "up the com port for this flashing process to work\n";
                
                Sleep(1000);
                
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                openArduinoComPort = true;
            
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;  
            }                                                                        
        }
        
        
        
        
        
        
        
        if (readArduinoResponseConfirmingHeIsReady == true)
        {
            readArduinoResponseConfirmingHeIsReady = false;
            
            
            cout << "reading in arduino response to see if he's ready\n";
            
            
            checkHowManyBytesArduinoHasWaitingInComPort = true;
            
            readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;                                           
        }
        
        
        
        
        
        
        
        if (checkHowManyBytesArduinoHasWaitingInComPort == true)
        {
            checkHowManyBytesArduinoHasWaitingInComPort = false;
            
            
            cout << "seeing how many bytes arduino has waiting in com port\n";
            
            
            arduinoComPortErrors = 0;
            numberOfBytesWaitingInArduinoReceiveBuffer = 0;
        
            checkingArduinoReceiveBufferSuccessful = ClearCommError(arduinoComPortHandle, &arduinoComPortErrors, &arduinoComPortStatus);
        
            
            seeingHowManyBytesAreWaitingInComPortCompleted = true;                                              
        }
        
        
        
        
        
        
        
        if (readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort == true && seeingHowManyBytesAreWaitingInComPortCompleted == true)
        {
            readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = false;
            
            seeingHowManyBytesAreWaitingInComPortCompleted = false;
            
            
            if (checkingArduinoReceiveBufferSuccessful == true)
            {
                numberOfBytesWaitingInArduinoReceiveBuffer = arduinoComPortStatus.cbInQue;
                
                
                cout << "numberOfBytesWaitingInArduinoReceiveBuffer: " << numberOfBytesWaitingInArduinoReceiveBuffer << endl;
                
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer > 0)
                {
                    cout << "there are some bytes in com port\n";
                    
                    
                    readInTheArduinoResponseBytes = true;
                    
                    readingArduinoResponseConfirmingHeIsReadyWaitingForReadingInTheResponseBytes = true;                                           
                }
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer <= 0)
                {
                    cout << "no bytes found in com port on this read...\n";
                    
                    
                    arduinoIsReadyForHex = false;
                    
                    seeingIfArduinoIsReadyCompleted = true;                                           
                }
            }
        
            if (checkingArduinoReceiveBufferSuccessful == false)
            {
                cout << "Failed to inspect Arduino COM port receive buffer. Windows error: " << GetLastError() << endl;
                
                
                cout << "attempting to open com port again - if arduino has tools > serial monitor\n";
                cout << "running, that might be already claiming our com port so close that to free\n";
                cout << "up the com port for this flashing process to work\n";
                
                Sleep(1000);
                
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                openArduinoComPort = true;
            
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;  
            }                                                                                                        
        }
        
        
        
        
        
        
        
        if (readInTheArduinoResponseBytes == true)
        {
            readInTheArduinoResponseBytes = false;
            
            
            cout << "reading in the arduino response bytes\n";
            
            
            
            numberOfBytesActuallyReceivedFromArduino = 0;
            
            numberOfBytesWeHaveRoomForInReceiveBuffer = sizeOfReceiveBuffer - receivedArduinoResponsePosition - 1;
            
            
            
            cout << "sizeOfReceiveBuffer: " << sizeOfReceiveBuffer << endl;
            cout << "receivedArduinoResponsePosition: " << receivedArduinoResponsePosition << endl;
            cout << "numberOfBytesWeHaveRoomForInReceiveBuffer: " << numberOfBytesWeHaveRoomForInReceiveBuffer << endl;
            
            
            
            
            weHaveRoomForBytes = true;
            
            if (numberOfBytesWeHaveRoomForInReceiveBuffer <= 0)
            {
                weHaveRoomForBytes = false; 
                
                cout << "we do not have room for more bytes in our receive buffer\n";
                cout << " - so skipping reading in the extra bytes for now\n";                                             
            }
            
            
            if (weHaveRoomForBytes == true)
            {
                if (numberOfBytesWaitingInArduinoReceiveBuffer < numberOfBytesWeHaveRoomForInReceiveBuffer)
                {
                    cout << "the number of bytes in areduino recieve buffer was less than the number\n";
                    cout << "of bytes we have room for so reading in the receive buffer into response array\n";
                    
                    readingArduinoResponseSuccessful = ReadFile(arduinoComPortHandle, receivedArduinoResponse + receivedArduinoResponsePosition, numberOfBytesWaitingInArduinoReceiveBuffer, &numberOfBytesActuallyReceivedFromArduino, NULL);
                }
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer >= numberOfBytesWeHaveRoomForInReceiveBuffer)
                {
                    cout << "the number of bytes in arduino receive buffer was more than the number\n";
                    cout << "of bytes we have room for - so reading in just some of them for now - up to\n";
                    cout << "the limit of space we have room for - in other words a partial read\n";
                    
                    readingArduinoResponseSuccessful = ReadFile(arduinoComPortHandle, receivedArduinoResponse + receivedArduinoResponsePosition, numberOfBytesWeHaveRoomForInReceiveBuffer, &numberOfBytesActuallyReceivedFromArduino, NULL);
                }                       
            }
            
            if (weHaveRoomForBytes == false)
            {
                cout << "our usb message receive buffer filled up completedly while searching for a message containing\n";
                cout << "an endline character - meaning alot of bytes came in but none had the endline character -\n";
                cout << "so we are setting response position to zero which will overwrite all that we have recieved\n";
                cout << "over USB so far - considering it rubbish as we just can't deal with all of it and need to find\n";
                cout << "a valid response that does contain that end line character\n";
                
                
                
                receivedArduinoResponsePosition = 0;                   
            }
            
            
            
            readingInResponseBytesCompleted = true;                                
        }
        
        
        
        
        
        
        
        if (readingArduinoResponseConfirmingHeIsReadyWaitingForReadingInTheResponseBytes == true && readingInResponseBytesCompleted == true)
        {
            readingArduinoResponseConfirmingHeIsReadyWaitingForReadingInTheResponseBytes = false;
            
            readingInResponseBytesCompleted = false;
            
            
            if (readingArduinoResponseSuccessful == true)
            {
                cout << "reading in arduino response was successful\n";
                
                receivedArduinoResponsePosition = receivedArduinoResponsePosition + numberOfBytesActuallyReceivedFromArduino;
                
                cout << "updated arduino response position: " << receivedArduinoResponsePosition << endl;
                
                
                
                receivedArduinoResponse[receivedArduinoResponsePosition] = '\0';
                
                
                if (readyForHexRetryCounter >= 3)
                {
                    cout << "RAW ARDUINO RESPONSE BUFFER AFTER THIRD RETRY:\n";
                    cout << receivedArduinoResponse << endl;
                    //system("Pause");
                }
                

                cout << "Received Arduino response so far: " << receivedArduinoResponse << endl;
                
                
                seeIfArduinoResponseContainsNewline = true;
                
                readingArduinoResponseConfirmingHeIsReadyForHexWaitingToSeeIfArduinoResponseContainsNewline = true;
            }
            
            if (readingArduinoResponseSuccessful == false)
            {
                cout << "Failed to read Arduino response. Windows error: " << GetLastError() << endl;
                
                cout << "closing com port and trying again\n";
                
                Sleep(1000);
                
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                openArduinoComPort = true;
            
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;  
            }                                                                                   
        }
        
        
        
        
        
        
        
        if (seeIfArduinoResponseContainsNewline == true)
        {
            seeIfArduinoResponseContainsNewline = false;
            
            
            cout << "seeing if arduino response contains a new line\n";
            
            
            
            arduinoResponseContainsNewline = false;
            
            countNum = 0;
            
            while (countNum < receivedArduinoResponsePosition)
            {
                if (receivedArduinoResponse[countNum] == '\n')
                {
                    arduinoResponseContainsNewline = true;
                    
                    positionOfFirstNewlineInArduinoResponse = countNum;
                    
                    countNum = receivedArduinoResponsePosition;
                    
                    cout << "the arduino response did in fact contain a new line\n";
                    cout << "the position of the new line in the response was: positionOfFirstNewlineInArduinoResponse: " << positionOfFirstNewlineInArduinoResponse << endl;
                    
                }
            
                countNum = countNum + 1;
            }
            
            
            
            checkingResponseForNewlineCompleted = true;                                    
        }
        
        
        
        
        
        
        
        if (readingArduinoResponseConfirmingHeIsReadyForHexWaitingToSeeIfArduinoResponseContainsNewline == true && checkingResponseForNewlineCompleted == true)
        {
            readingArduinoResponseConfirmingHeIsReadyForHexWaitingToSeeIfArduinoResponseContainsNewline = false;
            
            checkingResponseForNewlineCompleted = false;
            
            
            if (arduinoResponseContainsNewline == true)
            {
                grabArduinoMessageFromResponseUpToNewlineCharacter = true;
                
                readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter = true;
            }
            
            if (arduinoResponseContainsNewline == false)
            {
                cout << "Arduino message is incomplete. we say this because it did not contain a newline character\n";
                cout << "Waiting for more bytes.\n";
                
                checkHowManyBytesArduinoHasWaitingInComPort = true;
            
                readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;  
            }                                                                                               
        }
        
        
        
        
        
        
        
        if (grabArduinoMessageFromResponseUpToNewlineCharacter == true)
        {
            grabArduinoMessageFromResponseUpToNewlineCharacter = false;
            
            
            cout << "grabbing arduino message from response up to newline character\n";
            
            
            
            completedArduinoMessageLength = positionOfFirstNewlineInArduinoResponse + 1;

            countNum = 0;
            
            while (countNum < completedArduinoMessageLength)
            {
                completedArduinoMessage[countNum] = receivedArduinoResponse[countNum];
            
                countNum = countNum + 1;
            }
            
            
            completedArduinoMessage[completedArduinoMessageLength] = '\0';
            
            
            
            completedArduinoMessageString = completedArduinoMessage;
            
            cout << "arduino message contained in response up to newline: " << completedArduinoMessageString << endl;
            
            
            
            
            
            
            //cout << "now shifting what remains of arduino response beyond this first line\n";
            //cout << "we just pulled out of it over to left such that next line of the response\n";
            //cout << "is ready to be handled next time we swing through this code - to ensure we handle\n";
            //cout << "that next line of the response shortly\n";
            
            cout << "response before shifting it over to remove first portion up to newline was: \n\n";
            cout << receivedArduinoResponse << endl;
            
            
            positionAfterFirstNewlineInArduinoResponse = positionOfFirstNewlineInArduinoResponse + 1;
            
            remainingArduinoResponseLength = receivedArduinoResponsePosition - positionAfterFirstNewlineInArduinoResponse;
            
            //cout << "remainingArduinoResponseLength: " << remainingArduinoResponseLength << endl;
            
            
            countNum = 0;
            
            while (countNum < remainingArduinoResponseLength)
            {
                receivedArduinoResponse[countNum] = receivedArduinoResponse[positionAfterFirstNewlineInArduinoResponse + countNum];
            
                countNum = countNum + 1;
            }
            
            receivedArduinoResponsePosition = remainingArduinoResponseLength;
            
            receivedArduinoResponse[receivedArduinoResponsePosition] = '\0';
            
            
            cout << "and response post shifting it over to left to remove the portion we snatched out of it: \n\n";
            cout << receivedArduinoResponse << endl << endl << endl;
            
            
            
            
            grabbingArduinoResponseUpToNewlineCharacterCompleted = true;                                                       
        }
        
        
        
        
        
        
        
        if (readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter == true && grabbingArduinoResponseUpToNewlineCharacterCompleted == true)
        {
            readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter = false;
            
            grabbingArduinoResponseUpToNewlineCharacterCompleted = false;
            
            
            arduinoIsReadyForHex = false;
            
            if (completedArduinoMessageString == "READY\n")
            {
                arduinoIsReadyForHex = true;
                
                cout << "Arduino confirmed that it is ready to receive HEX firmware.\n";
                cout << "and we know this because the response contained in the portion of response\n";
                cout << "array up to newline was the ready in all caps we were looking to find\n";
            }
            
            
            if (arduinoIsReadyForHex == false)
            {
                cout << "message was received from arduino and had an endline character\n";
                cout << "but it was not a READY\n response which is what we are waiting \n";
                cout << "for - disregarding the response then\n";                         
            }
            
            
            seeingIfArduinoIsReadyCompleted = true;                                                                                                      
        }
        
        
        
        
        
        
        
        if (askingArduinoIfHeIsReadyForHexWaitingForHisResponseConfirmingHeIsReady == true && seeingIfArduinoIsReadyCompleted == true)
        {
            askingArduinoIfHeIsReadyForHexWaitingForHisResponseConfirmingHeIsReady = false;
            
            seeingIfArduinoIsReadyCompleted = false;
            
            
            if (arduinoIsReadyForHex == false)
            {
                if (remainingArduinoResponseLength > 0)
                {
                    cout << "remaining arduino response length was still greater than zero which means\n";
                    cout << "there is more to the arduino response we received from the response buffer\n";
                    cout << "the usb service gave us - so inspecting next line of it for a ready response\n";
                    //system("Pause");
                    cout << endl << endl << endl << endl << endl;
                    
                    seeIfArduinoResponseContainsNewline = true;
                
                    readingArduinoResponseConfirmingHeIsReadyForHexWaitingToSeeIfArduinoResponseContainsNewline = true;
                    
                    askingArduinoIfHeIsReadyForHexWaitingForHisResponseConfirmingHeIsReady = true;
                }
                
                if (remainingArduinoResponseLength <= 0)
                {
                    cout << "because remaining arduino response length is still 0 - IE we've read\n";
                    cout << "every line of arduino response and still not found the desired all caps -\n";
                    cout << "READY - that we were seeking, proceeding to send out ready for hex question\n";
                    cout << "again to arduino since he did not indicate he's ready yet\n";
                    
                    
                    readyForHexRetryCounter = readyForHexRetryCounter + 1;
                    
                    Sleep (500);   
                
                
                    textToSendArduino = "Ready for Hex?\n";
                    
                    sendTextMessageToArduino = true;
                    
                    askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = true;                               
                }                   
            }
            
            if (arduinoIsReadyForHex == true)
            {
                cout << "arduino responded that he was in fact ready for hex!\n";
                
                sendHexFileToArduino = true;
                
                flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = true;                         
            }                                                                          
        }
        
        
        
        
        
        
        
        if (sendHexFileToArduino == true)
        {
            sendHexFileToArduino = false;
            
            
            cout << "since arduino did indicate he's ready for hex, proceeding to try to send him some of hex file\n";
            
            
            
            attemptToOpenHexFile = true;
            
            flashingEscFirmwareWaitingForAttemptToOpenHexFile = true;                   
        }
        
        
        
        
        
        
        
        if (attemptToOpenHexFile == true)
        {
            attemptToOpenHexFile = false;
            
            
            totalNumberOfHexFileBytesRead = 0;
            
            
            hexFile.clear();
            
            hexFile.open(hexFileLocationString.c_str(), ios::in | ios::binary);

            openingHexFileSuccessful = hexFile.is_open(); 
            
            
            attemptToOpenHexFileCompleted = true;                         
        }
        
        
        
        
        
        
        
        if (flashingEscFirmwareWaitingForAttemptToOpenHexFile == true && attemptToOpenHexFileCompleted == true)
        {
            flashingEscFirmwareWaitingForAttemptToOpenHexFile = false;
            
            attemptToOpenHexFileCompleted = false;
            
            
            
            if (openingHexFileSuccessful == true)
            {
                cout << "Successfully opened HEX firmware file:\n";
                cout << hexFileLocationString << endl;
                
                grabSizeOfHexFileInBytes = true;
                
                flashingEscFirmwareWaitingForGrabbingSizeOfHexFileInBytes = true;
            }
        
            if (openingHexFileSuccessful == false)
            {
                cout << "Failed to open HEX firmware file:\n";
                cout << hexFileLocationString << endl;
                
                cout << "make sure the location is correct\n";
                cout << "trying again...\n";
                
                
                
                Sleep (1000);
                
                attemptToOpenHexFile = true;
            
                flashingEscFirmwareWaitingForAttemptToOpenHexFile = true;   
            }                                                      
        }
        
        
        
        
        
        
        
        if (grabSizeOfHexFileInBytes == true)
        {
            grabSizeOfHexFileInBytes = false;
            
            
            hexFile.seekg(0, ios::end);

            
            grabbingSizeOfHexFileInBytesCompleted = true;                         
        }
        
        
        
        
        
        
        
        if (flashingEscFirmwareWaitingForGrabbingSizeOfHexFileInBytes == true && grabbingSizeOfHexFileInBytesCompleted == true)
        {
            flashingEscFirmwareWaitingForGrabbingSizeOfHexFileInBytes = false;
            
            grabbingSizeOfHexFileInBytesCompleted = false;
            
            
            if (hexFile.good() == true)
            {
                hexFileSizeInBytes = hexFile.tellg();
                
                cout << "HEX file size: " << hexFileSizeInBytes << " bytes\n";
                
                hexFile.clear();
                hexFile.seekg(0, ios::beg);
                
                
                lastHexFilePacket = false;
                
                
                readHexFilePacket = true;
                
                flashingEscFirmwareWaitingForReadingHexFilePacket = true;
            }
            
            if (hexFile.good() == false)
            {
                cout << "hex file stream was corrupted somehow - trying to establish it again\n";
                
                Sleep (100);
                
                hexFile.close();
                
                attemptToOpenHexFile = true;
            
                flashingEscFirmwareWaitingForAttemptToOpenHexFile = true; 
            }                                                                  
        }
        
        
        
        
        
        
        
        if (readHexFilePacket == true)
        {
            readHexFilePacket = false;
            
            
            cout << "reading in hex file packet\n";
            
            
            numberOfBytesReadFromHexFile = 0;

            hexFile.read(hexFilePacket, hexFilePacketSize);
        
            numberOfBytesReadFromHexFile = hexFile.gcount();
            
            
            
            
            if (hexFile.eof() == true || numberOfBytesReadFromHexFile == 0)
            {
                lastHexFilePacket = true;
            }
            
            
            if (lastHexFilePacket == true && numberOfBytesReadFromHexFile > 0)
            {
                hexFilePaddingPosition = numberOfBytesReadFromHexFile;
            
                while (hexFilePaddingPosition < 32)
                {
                    hexFilePacket[hexFilePaddingPosition] = '0';
                    hexFilePaddingPosition = hexFilePaddingPosition + 1;
                }
            }
            

            
            readingHexFilePacketSuccessful = true;
            
            if (hexFile.bad() == true)
            {
                readingHexFilePacketSuccessful = false;
            }        
            
            
            readingHexFilePacketCompleted = true;              
        }
        
        
        
        
        
        
        
        if (flashingEscFirmwareWaitingForReadingHexFilePacket == true && readingHexFilePacketCompleted == true)
        {
            flashingEscFirmwareWaitingForReadingHexFilePacket = false;
            
            readingHexFilePacketCompleted = false;
            
            
            if (readingHexFilePacketSuccessful == true)
            {
                totalNumberOfHexFileBytesRead = totalNumberOfHexFileBytesRead + numberOfBytesReadFromHexFile;

                cout << "Read HEX packet successfully.\n";
                cout << "Bytes in this packet: " << numberOfBytesReadFromHexFile << endl;
                cout << "Total bytes read: " << totalNumberOfHexFileBytesRead << endl;    
                
                
                
                if (numberOfBytesReadFromHexFile > 0)
                {
                    writeTheHexPacketFileIntoComPort = true;
        
                    flashingEscFirmwareWaitingForWritingHexPacketFileIntoComPort = true;
                }
                
                if (numberOfBytesReadFromHexFile <= 0)
                {
                    cout << "Reached end of HEX file.\n";
                    
                    sendingHexFileToArduinoCompleted = true;
                }                             
            }  
            
            if (readingHexFilePacketSuccessful == false)
            {
                cout << "reading in a hex file packet failed\n";
                cout << "restarting WHOLE asking if arduino is ready for hex file process since\n";
                cout << "we can't close and reopen hex file without losing our position in reading it\n";
                cout << "in and like we just need to start over then...\n";
                
                Sleep (1000);
                
                hexFile.close();
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = false;    
                
                
                
                cout << "initiating sending .hex file to arduino for flashing the ESC\n";
            
            
                openArduinoComPort = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;  
            }                                                     
        }
        
        
        
        
        
        
        
        if (writeTheHexPacketFileIntoComPort == true)
        {
            writeTheHexPacketFileIntoComPort = false;
            
            
            cout << "writing the hex file packet to com port\n";
            
            
            
            numberOfBytesToSendToArduinoInHexPacket = numberOfBytesReadFromHexFile;

            if (lastHexFilePacket == true && numberOfBytesReadFromHexFile > 0)
            {
                numberOfBytesToSendToArduinoInHexPacket = 32;
            }
            
            

            numberOfBytesSentToArduinoInHexPacket = 0;
            
            sendingHexFilePacketToArduinoSuccessful = WriteFile(arduinoComPortHandle, hexFilePacket, numberOfBytesToSendToArduinoInHexPacket, &numberOfBytesSentToArduinoInHexPacket, NULL);                         
            
            
            
            writingHexFileToComPortCompleted = true;
        }
        
        
        
        
        
        
        
        if (flashingEscFirmwareWaitingForWritingHexPacketFileIntoComPort == true && writingHexFileToComPortCompleted == true)
        {
            flashingEscFirmwareWaitingForWritingHexPacketFileIntoComPort = false;
            
            writingHexFileToComPortCompleted = false;
            
            
            if (sendingHexFilePacketToArduinoSuccessful == true && numberOfBytesSentToArduinoInHexPacket == numberOfBytesToSendToArduinoInHexPacket)
            {
                cout << "Successfully sent HEX packet to Arduino.\n";
                cout << "Bytes sent: " << numberOfBytesSentToArduinoInHexPacket << endl;
                cout << "hexFilePacket: " << hexFilePacket << endl;
                
                //system("Pause");
                cout << endl << endl;
                
                
                
                grabVerificationResponseFromArduinoThatPacketWasReceived = true;
                
                flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = true;
            }
            
            
            if (sendingHexFilePacketToArduinoSuccessful == false || numberOfBytesSentToArduinoInHexPacket != numberOfBytesToSendToArduinoInHexPacket)
            {
                cout << "Failed to send the HEX packet.\n";
                
                if (numberOfBytesSentToArduinoInHexPacket != numberOfBytesReadFromHexFile)
                {
                    cout << "number of bytes sent to arduino in hex packet did not match number of bytes read from file for some reason\n";                                          
                }
                
                
                Sleep (1000);
                
                hexFile.close();
                
                closingArduinoComPortSuccessful = CloseHandle(arduinoComPortHandle);
                
                flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = false;    
                
                
                
                cout << "initiating sending .hex file to arduino for flashing the ESC\n";
            
            
                openArduinoComPort = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForOpeningComPort = true;  
            }                                                                 
        }
        
        
        
        
        
        
        
        if (grabVerificationResponseFromArduinoThatPacketWasReceived == true)
        {
            grabVerificationResponseFromArduinoThatPacketWasReceived = false;
            
            
            cout << "grabbing verification response from arduino that hex chunk packet was received\n";
            
            
            checkHowManyBytesArduinoHasWaitingInComPort = true;
            
            readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;                                                               
        }
        
        
        
        
        
        
        
        if (readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort == true && seeingHowManyBytesAreWaitingInComPortCompleted == true)
        {
            readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = false;
            
            seeingHowManyBytesAreWaitingInComPortCompleted = false;
            
            
            if (checkingArduinoReceiveBufferSuccessful == true)
            {
                numberOfBytesWaitingInArduinoReceiveBuffer = arduinoComPortStatus.cbInQue;
                
                cout << "numberOfBytesWaitingInArduinoReceiveBuffer: " << numberOfBytesWaitingInArduinoReceiveBuffer << endl;
                
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer > 0)
                {
                    failuresToFindUsbResponse = 0;
                    
                    cout << "there were more than zero bytes waiting in com port\n";
                    
                    readInTheArduinoResponseBytes = true;
                    
                    readingArduinoPacketReceivedResponseWaitingForReadingInTheResponseBytes = true;                                           
                }
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer <= 0)
                {
                    failuresToFindUsbResponse = failuresToFindUsbResponse + 1; 
                    
                    
                    if (failuresToFindUsbResponse < 50)
                    {
                        cout << "no response from arduino was found so far - checking com port again for one\n";
                        cout << "failuresToFindUsbResponse: " << failuresToFindUsbResponse << endl;
                        
                        //system("Pause");
                        
                        
                        Sleep(100);
                        
                        
                        checkHowManyBytesArduinoHasWaitingInComPort = true;
                
                        readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;                                         
                    }
                    
                    if (failuresToFindUsbResponse >= 50)
                    {
                        failuresToFindUsbResponse = 0;
                        
                        hexFile.close();
                        
                        
                        cout << "we have failed to read a arduino response claiming he's received our hex\n";
                        cout << "packet for 50 pulses now - giving up and going back to asking if he's\n";
                        cout << "ready for hex\n";
                        
                        
                        flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = false;
                        
                        flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = false;
                        
                        
                        
                        textToSendArduino = "Ready for Hex?\n";
                        
                        
                        sendTextMessageToArduino = true;
                        
                        askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = true;                                         
                    }                                           
                }
            }
        
            if (checkingArduinoReceiveBufferSuccessful == false)
            {
                cout << "Failed to inspect Arduino COM port receive buffer for reading in arduino packet\n";
                cout << "received response section. Windows error: " << GetLastError() << endl;
                
                
                cout << "attempting to check on the received buffer again...\n";
                
                Sleep(1000);
                
                
                
                checkHowManyBytesArduinoHasWaitingInComPort = true;
            
                readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true; 
            }                                                                                              
        }
        
        
        
        
        
        
        
        if (readingArduinoPacketReceivedResponseWaitingForReadingInTheResponseBytes == true && readingInResponseBytesCompleted == true)
        {
            readingArduinoPacketReceivedResponseWaitingForReadingInTheResponseBytes = false;
            
            readingInResponseBytesCompleted = false;
            
            
            if (readingArduinoResponseSuccessful == true)
            {
                cout << "reading in arduino response was successful\n";
                
                receivedArduinoResponsePosition = receivedArduinoResponsePosition + numberOfBytesActuallyReceivedFromArduino;
                
                cout << "updated arduino response position: " << receivedArduinoResponsePosition << endl;
                
                
                receivedArduinoResponse[receivedArduinoResponsePosition] = '\0';
            
                cout << "Received Arduino response so far: " << receivedArduinoResponse << endl;
                
                
                seeIfArduinoResponseContainsNewline = true;
                
                readingArduinoPacketReceivedResponseWaitingToSeeIfArduinoResponseContainsNewline = true;
            }
            
            if (readingArduinoResponseSuccessful == false)
            {
                cout << "Failed to read Arduino response. Windows error: " << GetLastError() << endl;
                
                cout << "trying to read from response file again\n";
                
                Sleep(1000);
                
                
                readInTheArduinoResponseBytes = true;
                    
                readingArduinoPacketReceivedResponseWaitingForReadingInTheResponseBytes = true; 
            }                                                                                   
        }
        
        
        
        
        
        
        
        if (readingArduinoPacketReceivedResponseWaitingToSeeIfArduinoResponseContainsNewline == true && checkingResponseForNewlineCompleted == true)
        {
            readingArduinoPacketReceivedResponseWaitingToSeeIfArduinoResponseContainsNewline = false;
            
            checkingResponseForNewlineCompleted = false;
            
            
            if (arduinoResponseContainsNewline == true)
            {
                grabArduinoMessageFromResponseUpToNewlineCharacter = true;
                
                readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter = true;
            }
            
            if (arduinoResponseContainsNewline == false)
            {
                cout << "Arduino message is incomplete. we say this because it did not contain a newline character\n";
                cout << "Waiting for more bytes.\n";
                
                checkHowManyBytesArduinoHasWaitingInComPort = true;
            
                readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;  
            }                                                                                               
        }
        
        
        
        
        
        
        
        if (readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter == true && grabbingArduinoResponseUpToNewlineCharacterCompleted == true)
        {
            readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter = false;
            
            grabbingArduinoResponseUpToNewlineCharacterCompleted = false;
            
            
            arduinoIsReadyForNextPacketChunkOfHex = false;
            
            if (completedArduinoMessageString == "PACKET RECEIVED\n")
            {
                arduinoIsReadyForNextPacketChunkOfHex = true;
                
                cout << "Arduino confirmed that it is ready to receive next packet chunk of hex firmware.\n";
            }
            
            
            if (arduinoIsReadyForNextPacketChunkOfHex == false)
            {
                cout << "message was received from arduino and had an endline character\n";
                cout << "but it was not a PACKET RECEIVED\n response which is what we are waiting \n";
                cout << "for - disregarding the response then\n";                         
            }
            
            
            verificationResponseCheckCompleted = true;                                                                                                      
        }
        
        
        
        
        
        
        
        if (flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved == true && verificationResponseCheckCompleted == true)
        {
            flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = false;
            
            verificationResponseCheckCompleted = false;
            
            
            if (arduinoIsReadyForNextPacketChunkOfHex == false)
            {
                if (remainingArduinoResponseLength > 0)
                {
                    cout << "remaining arduino response length was still greater than zero which means\n";
                    cout << "there is more to the arduino response we received from the response buffer\n";
                    cout << "the usb service gave us - so inspecting next line of it for a ready response\n";
                    //system("Pause");
                    cout << endl << endl << endl << endl << endl;
                    
                    seeIfArduinoResponseContainsNewline = true;
                
                    readingArduinoPacketReceivedResponseWaitingToSeeIfArduinoResponseContainsNewline = true;
                    
                    flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = true;
                }
                
                if (remainingArduinoResponseLength <= 0)
                {
                    failuresToConfirmReceiptOfHexPacketCount = failuresToConfirmReceiptOfHexPacketCount + 1; 
                    
                    if (failuresToConfirmReceiptOfHexPacketCount < 10)
                    {
                        cout << "because remaining arduino response length is still 0 - IE we've read\n";
                        cout << "every line of arduino response and still not found the desired all caps -\n";
                        cout << "PACKET RECEIVED - that we were seeking, proceeding to increment failures\n";
                        cout << "to confirm packet received by 1 and try again to find a packet received\n";
                        cout << "confirmation\n";
                        
                        cout << "failuresToConfirmReceiptOfHexPacketCount: " << failuresToConfirmReceiptOfHexPacketCount << endl;
                        
                        
                        Sleep (500);  
                        
                        grabVerificationResponseFromArduinoThatPacketWasReceived = true;
                
                        flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = true;                                         
                    }
                    
                    if (failuresToConfirmReceiptOfHexPacketCount >= 10)
                    {
                        failuresToConfirmReceiptOfHexPacketCount = 0;
                        
                        
                        cout << "we have failed to grab confirmation from arduino that he received our hex packet\n";
                        cout << "ten times - just falling back to trying to start over with ready for hex routine\n";
                        cout << "again at this point...\n";
                        
                        
                        Sleep (500); 
                        
                        
                        hexFile.close();
                        
                        textToSendArduino = "Ready for Hex?\n";
                        
                        
                        flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = false;
                        
                        
                        sendTextMessageToArduino = true;
                        
                        askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = true;                                         
                    }                     
                }                 
            }
            
            if (arduinoIsReadyForNextPacketChunkOfHex == true)
            {
                cout << "arduino was ready for next packet chunk of hex\n";
                
                if (lastHexFilePacket == false)
                {
                    failuresToConfirmReceiptOfHexPacketCount = 0;
                    
                    cout << "and last packet was not yet sent\n";
                    
                    readHexFilePacket = true;
                
                    flashingEscFirmwareWaitingForReadingHexFilePacket = true;                       
                }   
                
                if (lastHexFilePacket == true)
                {                   
                    cout << "but we already sent last packet prior to now\n";
                    
                    sendingHexFileToArduinoCompleted = true;                
                }
            }                                                                                     
        }
        
        
         

         
        
        
        
        if (flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino == true && sendingHexFileToArduinoCompleted == true)
        {
            flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = false;
            
            sendingHexFileToArduinoCompleted = false;
            
            
            
            
            cout << "sending hex file completed - we can do move onto doing other stuff or just nothing if\n";
            cout << "program is only intended to flash arduion's hex and be done\n";
            
            system("Pause");                                                                
        }
        
        
        
        
        
        
        
        
        if (GetAsyncKeyState(VK_CONTROL) && GetAsyncKeyState(VK_SPACE))
        {
            system("Pause");                          
        }
        
        
                   
    }
    
    
    
    
}





















