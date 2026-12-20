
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
            
            
            checkHowManyBytesArduinoHasWaitingInComPort = true;
            
            readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;                                           
        }
        
        
        
        
        
        
        
        if (checkHowManyBytesArduinoHasWaitingInComPort == true)
        {
            checkHowManyBytesArduinoHasWaitingInComPort = false;
            
            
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
                
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer > 0)
                {
                    readInTheArduinoResponseBytes = true;
                    
                    readingArduinoResponseConfirmingHeIsReadyWaitingForReadingInTheResponseBytes = true;                                           
                }
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer <= 0)
                {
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
            
            
            numberOfBytesActuallyReceivedFromArduino = 0;
            
            numberOfBytesWeHaveRoomForInReceiveBuffer = sizeOfReceiveBuffer - receivedArduinoResponsePosition - 1;
            
            
            weHaveRoomForBytes = true;
            
            if (numberOfBytesWeHaveRoomForInReceiveBuffer <= 0)
            {
                weHaveRoomForBytes = false;                                              
            }
            
            
            if (weHaveRoomForBytes == true)
            {
                if (numberOfBytesWaitingInArduinoReceiveBuffer < numberOfBytesWeHaveRoomForInReceiveBuffer)
                {
                    readingArduinoResponseSuccessful = ReadFile(arduinoComPortHandle, receivedArduinoResponse + receivedArduinoResponsePosition, numberOfBytesWaitingInArduinoReceiveBuffer, &numberOfBytesActuallyReceivedFromArduino, NULL);
                }
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer >= numberOfBytesWeHaveRoomForInReceiveBuffer)
                {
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
                receivedArduinoResponsePosition = receivedArduinoResponsePosition + numberOfBytesActuallyReceivedFromArduino;
                
                receivedArduinoResponse[receivedArduinoResponsePosition] = '\0';
            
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
            
            
            arduinoResponseContainsNewline = false;
            
            countNum = 0;
            
            while (countNum < receivedArduinoResponsePosition)
            {
                if (receivedArduinoResponse[countNum] == '\n')
                {
                    arduinoResponseContainsNewline = true;
                    
                    if (positionOfFirstNewlineInArduinoResponse == 0)
                    {
                        positionOfFirstNewlineInArduinoResponse = countNum;
                    }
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
                cout << "Complete Arduino message received: " << receivedArduinoResponse << endl;
                
                
                grabArduinoMessageFromResponseUpToNewlineCharacter = true;
                
                readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter = true;
            }
            
            if (arduinoResponseContainsNewline == false)
            {
                cout << "Arduino message is incomplete. Waiting for more bytes.\n";
                
                checkHowManyBytesArduinoHasWaitingInComPort = true;
            
                readingArduinoResponseConfirmingHeIsReadyWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;  
            }                                                                                               
        }
        
        
        
        
        
        
        
        if (grabArduinoMessageFromResponseUpToNewlineCharacter == true)
        {
            grabArduinoMessageFromResponseUpToNewlineCharacter = false;
            
            
            completedArduinoMessageLength = positionOfFirstNewlineInArduinoResponse + 1;

            countNum = 0;
            
            while (countNum < completedArduinoMessageLength)
            {
                completedArduinoMessage[countNum] = receivedArduinoResponse[countNum];
            
                countNum = countNum + 1;
            }
            
            completedArduinoMessageString = completedArduinoMessage;
            
            completedArduinoMessage[completedArduinoMessageLength] = '\0';
            
            
            positionAfterFirstNewlineInArduinoResponse = positionOfFirstNewlineInArduinoResponse + 1;
            
            remainingArduinoResponseLength = receivedArduinoResponsePosition - positionAfterFirstNewlineInArduinoResponse;
            
            countNum = 0;
            
            while (countNum < remainingArduinoResponseLength)
            {
                receivedArduinoResponse[countNum] = receivedArduinoResponse[positionAfterFirstNewlineInArduinoResponse + countNum];
            
                countNum = countNum + 1;
            }
            
            receivedArduinoResponsePosition = remainingArduinoResponseLength;
            
            receivedArduinoResponse[receivedArduinoResponsePosition] = '\0';
             
            
            
            grabbingArduinoResponseUpToNewlineCharacterCompleted = true;                                                       
        }
        
        
        
        
        
        
        
        if (readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter == true && grabbingArduinoResponseUpToNewlineCharacterCompleted == true)
        {
            readingArduinoResponseConfirmingHeIsReadyForHexWaitingForGrabbingArduinoMessageUpToNewlineCharacter = false;
            
            grabbingArduinoResponseUpToNewlineCharacterCompleted = false;
            
            
            arduinoIsReadyForHex = false;
            
            if (completedArduinoMessage == "READY\n")
            {
                arduinoIsReadyForHex = true;
                
                cout << "Arduino confirmed that it is ready to receive HEX firmware.\n";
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
                Sleep (500);   
                
                
                textToSendArduino = "Ready for Hex?\n";
                
                sendTextMessageToArduino = true;
                
                askingArduinoIfHeIsReadyForHexWaitingForSendingTextMessageToArduino = true;                       
            }
            
            if (arduinoIsReadyForHex == true)
            {
                sendHexFileToArduino = true;
                
                flashingEscFirmwareOntoEscWaitingForSendingHexFileToArduino = true;                         
            }                                                                          
        }
        
        
        
        
        
        
        
        if (sendHexFileToArduino == true)
        {
            sendHexFileToArduino = false;
            
            
            
            attemptToOpenHexFile = true;
            
            flashingEscFirmwareWaitingForAttemptToOpenHexFile = true;                   
        }
        
        
        
        
        
        
        
        if (attemptToOpenHexFile == true)
        {
            attemptToOpenHexFile = false;
            
            
            totalNumberOfHexFileBytesRead = 0;
            
            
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
            
            
            numberOfBytesReadFromHexFile = 0;

            hexFile.read(hexFilePacket, hexFilePacketSize);
        
            numberOfBytesReadFromHexFile = hexFile.gcount();
            
            
            if (hexFile.eof() == true || numberOfBytesReadFromHexFile == 0)
            {
                lastHexFilePacket = true;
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
            
            
            numberOfBytesSentToArduinoInHexPacket = 0;

            sendingHexFilePacketToArduinoSuccessful = WriteFile(arduinoComPortHandle, hexFilePacket, numberOfBytesReadFromHexFile, &numberOfBytesSentToArduinoInHexPacket, NULL);                                     
            
            
            
            writingHexFileToComPortCompleted = true;
        }
        
        
        
        
        
        
        
        if (flashingEscFirmwareWaitingForWritingHexPacketFileIntoComPort == true && writingHexFileToComPortCompleted == true)
        {
            flashingEscFirmwareWaitingForWritingHexPacketFileIntoComPort = false;
            
            writingHexFileToComPortCompleted = false;
            
            
            if (sendingHexFilePacketToArduinoSuccessful == true && numberOfBytesSentToArduinoInHexPacket == numberOfBytesReadFromHexFile)
            {
                cout << "Successfully sent HEX packet to Arduino.\n";
                cout << "Bytes sent: " << numberOfBytesSentToArduinoInHexPacket << endl;
                
                
                grabVerificationResponseFromArduinoThatPacketWasReceived = true;
                
                flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = true;
            }
        
            if (sendingHexFilePacketToArduinoSuccessful == false|| numberOfBytesSentToArduinoInHexPacket != numberOfBytesReadFromHexFile)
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
                
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer > 0)
                {
                    readInTheArduinoResponseBytes = true;
                    
                    readingArduinoPacketReceivedResponseWaitingForReadingInTheResponseBytes = true;                                           
                }
                
                if (numberOfBytesWaitingInArduinoReceiveBuffer <= 0)
                {
                    checkHowManyBytesArduinoHasWaitingInComPort = true;
            
                    readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;                                            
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
                receivedArduinoResponsePosition = receivedArduinoResponsePosition + numberOfBytesActuallyReceivedFromArduino;
                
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
                cout << "Complete Arduino message received: " << receivedArduinoResponse << endl;
                
                
                grabArduinoMessageFromResponseUpToNewlineCharacter = true;
                
                readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter = true;
            }
            
            if (arduinoResponseContainsNewline == false)
            {
                cout << "Arduino message is incomplete. Waiting for more bytes.\n";
                
                checkHowManyBytesArduinoHasWaitingInComPort = true;
            
                readingArduinoPacketReceivedResponseWaitingForCheckingHowManyBytesArduinoHasWaitingInComPort = true;  
            }                                                                                               
        }
        
        
        
        
        
        
        
        if (readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter == true && grabbingArduinoResponseUpToNewlineCharacterCompleted == true)
        {
            readingArduinoPacketReceivedResponseWaitingForGrabbingArduinoMessageUpToNewlineCharacter = false;
            
            grabbingArduinoResponseUpToNewlineCharacterCompleted = false;
            
            
            arduinoIsReadyForNextPacketChunkOfHex = false;
            
            if (completedArduinoMessage == "PACKET RECEIVED\n")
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
                cout << "grabbing next arduino response in effort to still get a packet received response verification\n";
                cout << "that we are waiting for before sending its next packet chunk of hex\n";
                
                grabVerificationResponseFromArduinoThatPacketWasReceived = true;
                
                flashingEscFirmwareWaitingForVerificationReponseFromArduinoThatPackageWasRecieved = true;                     
            }
            
            if (arduinoIsReadyForNextPacketChunkOfHex == true)
            {
                if (lastHexFilePacket == false)
                {
                    readHexFilePacket = true;
                
                    flashingEscFirmwareWaitingForReadingHexFilePacket = true;                       
                }   
                
                if (lastHexFilePacket == true)
                {                   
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
        
        
        
        
        
        
        
        
        
        
        
                   
    }
    
    
    
    
}





















