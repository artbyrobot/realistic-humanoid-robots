
/*

Instructions:

-if you connect the arduino mega's D51 (PB2) pin to the esc, this will upload our custom .hex
firmware to the ESC using 19200 baud and using bitbanged uart frames
-we can feed in a different digital IO pin than D51 for this later so arduino can flash any
ESC on any of its digital IO pins at any time which would be nice and convenient when ON robot -
to do this we'd just tweak this code to change that pin and upload the corrected pin version
to the arduion with arduino ide sketch upload of this


-in our serial.begin code it says 115200 as the baud rate so when you open in arduino ide the
tools > serial monitor, selected 115200 as the baud rate from the dropdown to be able to see
serial.print statements there...

-note: blheli application space firmware times out if pin is high in under a second and hands off
operations to bootloader to takeover and bootloader listens for a handshake and it listens first
for the line to go low - so leaving it high for one second ensures esc will get bootloader listening
and when we go low as start of our bootloader handshake transmission, bootloader is the one listneing
if we did this one second high thing...





index

our to do list section
variables declarations section





nextSection                 our to do list section

    ------to do------
    
    
    
    
    
    
    
*/



const byte escSignalPin = 51;
unsigned int bootloaderHandshakeCRC = 0;
byte bootloaderHandshakeMessage[6] = {'B', 'L', 'H', 'e', 'l', 'i'};
byte bootloaderHandshakeTransmission[21];
byte byteToTransmit = 0;
byte bitIndex = 0;
byte bitTimeRemainder = 0;
unsigned int bitTimeTarget = 0;
byte previousInterruptState = 0;
byte escBootloaderResponse[9];
byte receivedEscResponseByte = 0;
byte receivedEscResponseBitCount = 0;
byte receiveEscResponseStartBitTimeoutOverflowCount = 0;
bool escBootloaderResponseTimedOut = false;
bool escBootloaderResponseFramesWereValid = true;
bool escBootloaderResponseMessageWasCorrect = false;
bool attemptToRestartEscToEnterItsListeningSequenceStartupMode = false;
bool flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = false;
bool attemptToRestartEscCompleted = false;
bool sendEscHandshakeRequestToEnterItsProgrammingModeState = false;
bool flashNewHexToEscWaitingForSendingEscHandshakeRequestToEnterItsProgrammingModeState = false;
byte messageIndex = 0;
int countNum = 0;
byte transmitByteCount = 0;
bool enterNestedBitbangTimingLoop = false;
bool transmitAByteWithBitbangedUartFrame = false;
bool sendingEscHandshakeWaitingForTransmittingAByteWithBitbangedUartFrame = false;
bool transmittingAByteWithBitbangedUartFrameCompleted = false;
bool sendingEscHandshakeRequestCompleted = false;
bool grabAByteFromEscResponse = false;
bool waitForStartBitOfEscResponse = false;
bool listeningForEscResponseWaitingForGrabbingEscStartBit = false;
bool grabRemainderOfEscStartBitAndValidateStartBitDuration = false;
bool grabbingAByteOfEscResponseWaitingForGrabbingAndValidatingRestOfStartBitDuration = false;
bool grabbingAndValidatingRestOfStartBitCompleted = false;
byte receivedEscResponseByteCount = 0;
bool verifyThatBootloaderResponseWasAValidResponse = false;
bool flashNewHexToEscWaitingForVerifyingThatBootloaderResponseWasAValidResponse = false;
bool verifyingEscResponseWasValidCompleted = false;
unsigned int escResponseStartBitDetectedAt = 0;
bool grabbingResponseFromBootloaderOfEscWaitingForGrabbingAByteFromEscResponse = false;
bool grabbingAByteFromEscResponseCompleted = false;
bool grabResponseFromBootloaderOfEsc = false;
bool flashNewHexToEscWaitingForListeningForEscResponseForGrabbingResponseOfBootloaderOfEsc = false;
bool waitingForEscStartBitCompleted = false;
bool grabEightDataBits = false;
bool grabbingAByteOfEscResponseWaitingForGrabbingEightDataBits = false;
bool grabbingEightDataBitsCompleted = false;
bool listeningForEscResponseCompleted = false;
char incomingUSBMessage[64];
int incomingUSBMessagePosition = 0;
char incomingCharacter;
String incomingUSBMessageString;
char incomingHexDataChunk[35];
int incomingHexDataBufferPosition = 0;
char hexRecord[525];
byte  hexRecordByteCount = 0;
unsigned int hexRecordAddress = 0;
byte dataFromHexRecord[255];
bool convertHexRecordByteCountFromAsciiToANumber = false;
bool flashNewHexToEscWaitingForConvertingHexRecordByteCountFromAsciiToANumber = false;
bool convertingHexRecordByteCountFromAsciiToANumberCompleted = false;
bool hexRecordByteCountConversionSucceeded = false;
bool firstHexRecordByteCountCharacterConvertedSuccessfully = false;
bool secondHexRecordByteCountCharacterConvertedSuccessfully = false;
byte firstHexRecordByteCountCharacterNumericValue = 0;
byte secondHexRecordByteCountCharacterNumericValue = 0;
bool verifyHexRecordHasExpectedNumberOfCharacters = false;
bool flashNewHexToEscWaitingForVerifyingHexRecordHasExpectedNumberOfCharacters = false;
bool verifyingHexRecordHasExpectedNumberOfCharactersCompleted = false;
bool hexRecordHasExpectedNumberOfCharacters = false;
int expectedHexRecordCharacterCount = 0;
bool verifyHexRecordAddressCharactersAreHexadecimal = false;
bool flashNewHexToEscWaitingForVerifyingHexRecordAddressCharactersAreHexadecimal = false;
bool verifyingHexRecordAddressCharactersAreHexadecimalCompleted = false;
bool hexRecordAddressCharactersAreHexadecimal = false;
bool verifyingHexRecordAddressConversionCompleted = false;
bool hexRecordAddressWasSuccessfullyConverted = false;
bool firstHexRecordAddressCharacterWasConverted = false;
bool secondHexRecordAddressCharacterWasConverted = false;
bool thirdHexRecordAddressCharacterWasConverted = false;
bool fourthHexRecordAddressCharacterWasConverted = false;
unsigned int firstHexRecordAddressDigit = 0;
unsigned int secondHexRecordAddressDigit = 0;
unsigned int thirdHexRecordAddressDigit = 0;
unsigned int fourthHexRecordAddressDigit = 0;
bool verifyHexRecordTypeCharactersAreHexadecimal = false;
bool hexRecordTypeCharactersAreHexadecimal = false;
bool firstHexRecordTypeCharacterIsHexadecimal = false;
bool secondHexRecordTypeCharacterIsHexadecimal = false;
bool verifyingHexRecordTypeCharactersAreHexadecimalCompleted = false;
bool flashNewHexToEscWaitingForVerifyingHexRecordTypeCharactersAreHexadecimal = false;
byte escApplicationExitCommandTransmission[4] = {0x00, 0x01, 0xC1, 0xC0};
bool transmitEscBootloaderExitCommand= false;
bool flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommandWithBitbangedUartFrame = false;
bool transmittingEscBootloaderExitCommandCompleted= false;
byte crcMessage[255];
unsigned int crcMessageLength;
unsigned int crcOfMessage;
bool calculateCrcOfMessage = false;
bool sendingEscHandshakeRequestWaitingForCalculatingCrcOfMessage = false;
bool calculatingCrcOfMessageCompleted = false;
bool crcLeastSignificantBitIsOne = false;
byte escSetAddressCommandTransmission[6];
bool sendEscBootloaderSetAddressCommand = false;
bool sendEscBootloaderSetAddressCommandWaitingForCalculatingCrcOfMessage = false;
bool sendingEscBootloaderSetAddressCommandCompleted = false;
bool flashNewHexToEscWaitingForSendingEscBootloaderSetAddressCommand = false;
bool flashNewHexToEscWaitingForTransmittingEscSetAddressCommandWithBitbangedUartFrame = false;
byte escSetBufferCommandTransmission[263];
unsigned int escSetBufferCommandTransmissionLength;
unsigned int escSetBufferCommandHeaderCrc;
unsigned int escSetBufferCommandDataCrc;
unsigned int escSetBufferDataBytePosition;
unsigned int escSetBufferDataCrcBytePosition;
bool sendEscBootloaderSetBufferCommand = false;
bool sendEscBootloaderSetBufferCommandWaitingForCalculatingHeaderCrcOfMessage = false;
bool sendEscBootloaderSetBufferCommandWaitingForCalculatingDataCrcOfMessage = false;
bool flashNewHexToEscWaitingForSendingEscBootloaderSetBufferCommand = false;
bool flashNewHexToEscWaitingForTransmittingEscSetBufferCommandWithBitbangedUartFrame = false;
bool sendingEscBootloaderSetBufferCommandCompleted = false;
unsigned int escBootloaderResponseExpectedByteCount = 9;
byte escProgramFlashCommandTransmission[4];
bool sendEscBootloaderProgramFlashCommand = false;
bool sendEscBootloaderProgramFlashCommandWaitingForCalculatingCrcOfMessage = false;
bool sendingEscBootloaderProgramFlashCommandCompleted = false;
bool flashNewHexToEscWaitingForSendingEscBootloaderProgramFlashCommand = false;
bool flashNewHexToEscWaitingForTransmittingEscProgramFlashCommandWithBitbangedUartFrame = false;
bool flashNewHexToEscWaitingForListeningForEscResponseForProgramFlashCommand = false;
bool flashNewHexToEscWaitingForVerifyingThatProgramFlashCommandBootloaderResponseWasAValidResponse = false;
bool attemptToGrabChunkOfHexFileCompleted = false;
bool attemptToGrabChunkOfHexFileFromUsb = false;
bool convertHexRecordAddressFromAsciiToANumber = false;
bool convertHexRecordDataFromAsciiToBytes = false;
bool currentHexRecordDataCharacterIsHexadecimal = false;
bool determineIfHexRecordIsDataOrEndOfFile = false;
bool determiningIfHexRecordIsDataOrEndOfFileCompleted = false;
bool feedPacketIntoHexRecordArray = false;
bool feedingPacketIntoArrayCompleted = false;
bool flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = false;
bool flashNewHexToEscWaitingForConvertingHexRecordAddressFromAsciiToANumber = false;
bool flashNewHexToEscWaitingForConvertingHexRecordDataFromAsciiToBytes = false;
bool flashNewHexToEscWaitingForDeterminingIfHexRecordIsDataOrEndOfFile = false;
bool flashNewHexToEscWaitingForFeedingPacketIntoHexRecordArray = false;
bool flashNewHexToEscWaitingForListeningForEscResponseForSetAddressCommand = false;
bool flashNewHexToEscWaitingForListeningForEscResponseForSetBufferCommand = false;
bool flashNewHexToEscWaitingForPrintingTheBootloaderResponseMessage = false;
bool flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = false;
bool flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommand = false;
bool flashNewHexToEscWaitingForVerifyingHexRecordDataCharactersAreHexadecimal = false;
bool flashNewHexToEscWaitingForVerifyingThatHexRecordByteCountCharactersAreHexadecimal = false;
bool flashNewHexToEscWaitingForVerifyingThatSetAddressCommandBootloaderResponseWasAValidResponse = false;
bool flashNewHexToEscWaitingForVerifyingThatSetBufferCommandBootloaderResponseWasAValidResponse = false;
bool flashNewHexToEscWaitingToVerifyThatHexRecordBeginsWithAColon = false;
bool fullHexRecordReadyForProcessing = false;
bool hexRecordBeginsWithColon = false;
bool hexRecordByteCountCharactersAreHexadecimal = false;
int hexRecordCount = 0;
byte hexRecordDataBytePosition = 0;
int hexRecordDataCharacterEndingPosition = 0;
bool hexRecordDataCharactersAreHexadecimal = false;
byte hexRecordDataFirstCharacterValue = 0;
bool hexRecordDataFirstCharacterWasSuccessfullyConverted = false;
byte hexRecordDataSecondCharacterValue = 0;
bool hexRecordDataSecondCharacterWasSuccessfullyConverted = false;
bool hexRecordDataWasSuccessfullyConverted = false;
bool hexRecordIsDataRecord = false;
bool hexRecordIsEndOfFileRecord = false;
bool hexRecordTypeIsSupported = false;
bool printTheBootloaderResponseMessage = false;
bool printingTheBootloaderReponseMessageCompleted = false;
bool readyForHexCheckCompleted = false;
bool seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = false;
int totalHexRecordSize = 0;
bool verifyHexRecordBeginsWithAColon = false;
bool verifyHexRecordByteCountCharactersAreHexadecimal = false;
bool verifyHexRecordDataCharactersAreHexadecimal = false;
bool verifyingHexRecordBeginsWithColonCompleted = false;
bool verifyingHexRecordByteCountCharactersAreHexadecimalCompleted = false;
bool verifyingHexRecordDataCharactersAreHexadecimalCompleted = false;
bool verifyingHexRecordDataConversionCompleted = false;
int whereWeLeftOffProcessingIncomingHexDataBuffer = 0;
int failedUsbChecksCount = 0;
bool someDataWasInUsbBuffer = false;
int totalCharactersInIncomingHexDataChunk = 0;
bool endLineWasHitInBuffer = false;
bool performPreliminaryHexRecordValidationCheck = false;
bool feedingHexRecordPacketIntoArrayWaitingForPreliminaryHexRecordValidationCheck = false;
bool hexRecordFeedingProcessCanResume = false;
bool startingFreshHexRecordProcess = false;
String someString;
bool preliminaryValidationOfMessageCheckCompleted = false;
bool proceedWithHexRecordProcessingSteps = false;
int rereadHexDataAttempts = 0;
bool hexRecordReceptionHasBegun = false;
char readyForHexMessage[15] = "Ready for Hex?";
int anExtraReadyForHexMessageMatchPosition = 0;
bool incomingLineCouldBeAnExtraReadyForHexMessage = true;
bool desktopRequestedProtocolRestart = false;
bool currentCharacterMatchedAnExtraReadyForHexMessage = false;
bool currentLineWasAnExtraReadyForHexMessage = false;
bool continueWithPreliminaryValidationCheck = false;
int extraReadyForHexMessagesReceivedBeforeHexRecord = 0;












bool flashNewHexToESC = true;






void setup()
{
  Serial.begin(115200);
  
  Serial.println(F("\n\n\n\n\nSETUP STARTED"));
  
  pinMode(escSignalPin, INPUT);

  digitalWrite(escSignalPin, LOW);
}






void loop()
{
    
    
        
    if (flashNewHexToESC == true)
    {
        flashNewHexToESC = false;
        
        
        Serial.print(F("Starting ESC firmware update...\n"));      
        
        
        attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;
        
        flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;           
    }              
    
    
    
    
    
    
    
    if (attemptToRestartEscToEnterItsListeningSequenceStartupMode == true)
    {
        attemptToRestartEscToEnterItsListeningSequenceStartupMode = false;
        
        
        
        Serial.print(F("attempting to perform initial handshake with ESC bootloader now\n"));
        Serial.print(F("getting ESC into bootloader listening mode by allowing a 1 second pause while signal pin is high.\n"));   
        
        
        //D51 is set to input mode - which is floating high impedence mode which if we do this
        //for 1 full second, esc application space firmware will timeout and handover control to
        //its bootloader section which will listen indefinitely for line to go low which is what
        //we do as part of our handshake with bootloader
        
        
        PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
        DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input
        
        
        delay(1000);  // Allow 1 second for ESC bootloader entry
        
        
        attemptToRestartEscCompleted = true;                                                     
    }
    
    
    
    
    
    
    
    if (flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode == true && attemptToRestartEscCompleted == true)
    {
        flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = false;
        
        attemptToRestartEscCompleted = false;
        
        
        /*
        
        //D51 is set to input mode - which is floating high impedence mode so it can read
        //from esc next a response message
        
        PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
        DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input
                
        
        
        
        
        while (true)
        {
            if ((PINB & _BV(PB2)) == 0)
            {
                Serial.print(F("orignal signal line says low\n"));      
            }
            
            if ((PINB & _BV(PB2)) != 0)
            {
                Serial.print(F("orignal signal line says high\n"));        
            }
            
            if ((PINB & _BV(PB2)) == 0)
            {
                Serial.print(F("orignal signal line says low\n"));      
            }
            
            if ((PINB & _BV(PB2)) != 0)
            {
                Serial.print(F("orignal signal line says high\n"));        
            }     
        }
        */
        
        
        
        
        sendEscHandshakeRequestToEnterItsProgrammingModeState = true;
        
        flashNewHexToEscWaitingForSendingEscHandshakeRequestToEnterItsProgrammingModeState = true;                                                                                 
    }
    
    
    
    
    
    
    
    if (sendEscHandshakeRequestToEnterItsProgrammingModeState == true)
    {
        sendEscHandshakeRequestToEnterItsProgrammingModeState = false;
        
        
        Serial.print(F("calculating crc of bootloader handshake.\n"));  
        
        
        //bootloaderHandshakeMessage[6] = {'B', 'L', 'H', 'e', 'l', 'i'};
        
        countNum = 0;

        while (countNum < 6)
        {
            crcMessage[countNum] = bootloaderHandshakeMessage[countNum];

            countNum = countNum + 1;
        }

        crcMessageLength = 6;


        calculateCrcOfMessage = true;

        sendingEscHandshakeRequestWaitingForCalculatingCrcOfMessage = true;
    }






    
    if (calculateCrcOfMessage == true)
    {
        calculateCrcOfMessage = false;


        crcOfMessage = 0;
        messageIndex = 0;


        while (messageIndex < crcMessageLength)
        {
            crcOfMessage = crcOfMessage ^ crcMessage[messageIndex];


            countNum = 0;

            while (countNum < 8)
            {
                crcLeastSignificantBitIsOne = ((crcOfMessage & 1) == 1);

                if (crcLeastSignificantBitIsOne == true)
                {
                    crcOfMessage = (crcOfMessage >> 1) ^ 0xA001;
                }

                if (crcLeastSignificantBitIsOne == false)
                {
                    crcOfMessage = crcOfMessage >> 1;
                }

                countNum = countNum + 1;
            }

            messageIndex = messageIndex + 1;
        }


        calculatingCrcOfMessageCompleted = true;
    }






    if (sendingEscHandshakeRequestWaitingForCalculatingCrcOfMessage == true && calculatingCrcOfMessageCompleted == true)
    {
        sendingEscHandshakeRequestWaitingForCalculatingCrcOfMessage = false;

        calculatingCrcOfMessageCompleted = false;


        bootloaderHandshakeCRC = crcOfMessage;


        countNum = 0;

        while (countNum < 12)
        {
            bootloaderHandshakeTransmission[countNum] = 0x00;

            countNum = countNum + 1;
        }

        bootloaderHandshakeTransmission[12] = 0x0D;


        countNum = 0;

        while (countNum < 6)
        {
            bootloaderHandshakeTransmission[13 + countNum] = bootloaderHandshakeMessage[countNum];

            countNum = countNum + 1;
        }


        bootloaderHandshakeTransmission[19] = lowByte(bootloaderHandshakeCRC);
        bootloaderHandshakeTransmission[20] = highByte(bootloaderHandshakeCRC);

        
    
        
        Serial.print(F("transmitting handshake\n")); 
        
        
        transmitByteCount = 0;
        
        byteToTransmit = bootloaderHandshakeTransmission[transmitByteCount];
        
        
        
        enterNestedBitbangTimingLoop = true;
        
        transmitAByteWithBitbangedUartFrame = true;
        
        sendingEscHandshakeWaitingForTransmittingAByteWithBitbangedUartFrame = true;
    }
    
    
    
    
    
    
    
    while (enterNestedBitbangTimingLoop == true)
    {
    
    
        if (transmitAByteWithBitbangedUartFrame == true)
        {
            transmitAByteWithBitbangedUartFrame = false;
            
            
            previousInterruptState = SREG;
            
            cli(); //disables interrupts to avoid timing disruptions
    
            // Configure Timer1 for normal counting at 16 MHz.
            TCCR1A = 0;
            TCCR1B = 0;
            TIMSK1 = 0;
            TCNT1 = 0;
    
            // Clear the output latch and release D51.
            PORTB = PORTB & ~_BV(PB2);
            DDRB = DDRB & ~_BV(DDB2);
    
            // Start Timer1 without a prescaler.
            TCCR1B = _BV(CS10);
    
            bitTimeTarget = TCNT1 + 833;
            bitTimeRemainder = 0;
            bitIndex = 0;
    
            // UART START BIT: pull D51 LOW.
            DDRB = DDRB | _BV(DDB2);
    
            // Transmit eight data bits, least-significant bit first.
            while (bitIndex < 8)
            {
                while ((int16_t)(TCNT1 - bitTimeTarget) < 0)
                {
                }
    
                if ((byteToTransmit & (1 << bitIndex)) == 0)
                {
                    // ZERO: pull D51 LOW.
                    DDRB = DDRB | _BV(DDB2);
                }
                else
                {
                    // ONE: release D51.
                    DDRB = DDRB & ~_BV(DDB2);
                }
    
                bitIndex = bitIndex + 1;
    
                // Schedule the next bit boundary.
                bitTimeTarget = bitTimeTarget + 833;
                bitTimeRemainder = bitTimeRemainder + 1;
    
                if (bitTimeRemainder == 3)
                {
                    bitTimeTarget = bitTimeTarget + 1;
                    bitTimeRemainder = 0;
                }
            }
    
            // Wait for the final data bit to finish.
            while ((int16_t)(TCNT1 - bitTimeTarget) < 0)
            {
            }
    
            // UART STOP BIT: release D51. - stop bit means 1/high
            DDRB = DDRB & ~_BV(DDB2);
    
            // Schedule completion of the stop bit.
            bitTimeTarget = bitTimeTarget + 833;
            bitTimeRemainder = bitTimeRemainder + 1;
    
            if (bitTimeRemainder == 3)
            {
                bitTimeTarget = bitTimeTarget + 1;
                bitTimeRemainder = 0;
            }
    
            while ((int16_t)(TCNT1 - bitTimeTarget) < 0)
            {
            }
    
            // Stop Timer1.
            TCCR1B = 0;
    
            SREG = previousInterruptState;
            
            
            transmitByteCount = transmitByteCount + 1; 
            
            
            
            transmittingAByteWithBitbangedUartFrameCompleted = true;                                       
        }
        
        
        
        
        
        
        
        if (sendingEscHandshakeWaitingForTransmittingAByteWithBitbangedUartFrame == true && transmittingAByteWithBitbangedUartFrameCompleted == true)
        {
            sendingEscHandshakeWaitingForTransmittingAByteWithBitbangedUartFrame = false;
            
            transmittingAByteWithBitbangedUartFrameCompleted = false;
            
            
            
            if (transmitByteCount < 21)
            {
                byteToTransmit = bootloaderHandshakeTransmission[transmitByteCount];
                
                transmitAByteWithBitbangedUartFrame = true;
                
                sendingEscHandshakeWaitingForTransmittingAByteWithBitbangedUartFrame = true;                      
            } 
            
            if (transmitByteCount >= 21)
            {
                //D51 is set to input mode - which is floating high impedence mode so it can read
                //from esc next a response message
                
                PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
                DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input
                
                
                
                enterNestedBitbangTimingLoop = false;
                
                sendingEscHandshakeRequestCompleted = true;                      
            }                                                                          
        } 
        
        
        
        
        
        
        
        if (flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommandWithBitbangedUartFrame == true && transmittingAByteWithBitbangedUartFrameCompleted == true)
        {
            flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommandWithBitbangedUartFrame = false;

            transmittingAByteWithBitbangedUartFrameCompleted = false;


            if (transmitByteCount < 4)
            {
                byteToTransmit = escApplicationExitCommandTransmission[transmitByteCount];

                transmitAByteWithBitbangedUartFrame = true;

                flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommandWithBitbangedUartFrame = true;
            }


            if (transmitByteCount >= 4)
            {
                //D51 is set to input mode - which is floating high impedence mode so it can read
                //from esc next a response message
                
                PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
                DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input
                
                

                enterNestedBitbangTimingLoop = false;

                transmittingEscBootloaderExitCommandCompleted = true;
            }
        }






        
        if (flashNewHexToEscWaitingForTransmittingEscSetAddressCommandWithBitbangedUartFrame == true && transmittingAByteWithBitbangedUartFrameCompleted == true)
        {
            flashNewHexToEscWaitingForTransmittingEscSetAddressCommandWithBitbangedUartFrame = false;
    
            transmittingAByteWithBitbangedUartFrameCompleted = false;
    
    
            if (transmitByteCount < 6)
            {
                byteToTransmit = escSetAddressCommandTransmission[transmitByteCount];
    
                transmitAByteWithBitbangedUartFrame = true;
    
                flashNewHexToEscWaitingForTransmittingEscSetAddressCommandWithBitbangedUartFrame = true;
            }
    
            if (transmitByteCount >= 6)
            {
                //D51 is set to input mode - which is floating high impedence mode so it can read
                //from esc next a response message
                
                PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
                DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input
                
                
                
                
                enterNestedBitbangTimingLoop = false;
                
                escBootloaderResponseExpectedByteCount = 1;
                
                
                
                grabResponseFromBootloaderOfEsc = true;
                                    
                flashNewHexToEscWaitingForListeningForEscResponseForSetAddressCommand = true;
            }
        }






        if (flashNewHexToEscWaitingForTransmittingEscSetBufferCommandWithBitbangedUartFrame == true && transmittingAByteWithBitbangedUartFrameCompleted == true)
        {
            flashNewHexToEscWaitingForTransmittingEscSetBufferCommandWithBitbangedUartFrame = false;
    
            transmittingAByteWithBitbangedUartFrameCompleted = false;
    
    
            if (transmitByteCount < escSetBufferCommandTransmissionLength)
            {
                byteToTransmit = escSetBufferCommandTransmission[transmitByteCount];
    
                transmitAByteWithBitbangedUartFrame = true;
    
                flashNewHexToEscWaitingForTransmittingEscSetBufferCommandWithBitbangedUartFrame = true;
            }
    
            if (transmitByteCount >= escSetBufferCommandTransmissionLength)
            {
                //D51 is set to input mode - which is floating high impedence mode so it can read
                //from esc next a response message
                
                PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
                DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input
                
                
    
                enterNestedBitbangTimingLoop = false;
                
                
                
                
                
                enterNestedBitbangTimingLoop = false;

                escBootloaderResponseExpectedByteCount = 1;



                grabResponseFromBootloaderOfEsc = true;

                flashNewHexToEscWaitingForListeningForEscResponseForSetBufferCommand = true;
                
                //sendingEscBootloaderSetBufferCommandCompleted = true;
            }
        }
        






        if (flashNewHexToEscWaitingForTransmittingEscProgramFlashCommandWithBitbangedUartFrame == true && transmittingAByteWithBitbangedUartFrameCompleted == true)
        {
            flashNewHexToEscWaitingForTransmittingEscProgramFlashCommandWithBitbangedUartFrame = false;

            transmittingAByteWithBitbangedUartFrameCompleted = false;


            if (transmitByteCount < 4)
            {
                byteToTransmit = escProgramFlashCommandTransmission[transmitByteCount];

                transmitAByteWithBitbangedUartFrame = true;

                flashNewHexToEscWaitingForTransmittingEscProgramFlashCommandWithBitbangedUartFrame = true;
            }

            if (transmitByteCount >= 4)
            {
                //D51 is set to input mode - which is floating high impedence mode so it can read
                //from esc next a response message

                PORTB = PORTB | _BV(PB2);  // Enable internal pull-up
                DDRB = DDRB & ~_BV(DDB2);  // Set D51 as input


                enterNestedBitbangTimingLoop = false;

                escBootloaderResponseExpectedByteCount = 1;
            
            
            
                grabResponseFromBootloaderOfEsc = true;
            
                flashNewHexToEscWaitingForListeningForEscResponseForProgramFlashCommand = true;
            }
        }
        
        
        
        
        
                                        
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForSendingEscHandshakeRequestToEnterItsProgrammingModeState == true && sendingEscHandshakeRequestCompleted == true)
    {
        flashNewHexToEscWaitingForSendingEscHandshakeRequestToEnterItsProgrammingModeState = false;
        
        sendingEscHandshakeRequestCompleted = false;
        
        
        
        escBootloaderResponseExpectedByteCount = 9;

                
        
        grabResponseFromBootloaderOfEsc = true;
        
        flashNewHexToEscWaitingForListeningForEscResponseForGrabbingResponseOfBootloaderOfEsc = true;                                                                                       
    }
    
    
    
    
    
    
    
    if (grabResponseFromBootloaderOfEsc == true)
    {
        grabResponseFromBootloaderOfEsc = false;
        
        
        
        receivedEscResponseByteCount = 0;
        
        
        
        countNum = 0;

        while (countNum < 9)
        {
            escBootloaderResponse[countNum] = 0;
        
            countNum = countNum + 1;
        }
        

        
        //listening for UART response from ESC
        // UART idle is HIGH. A byte begins with a LOW start bit.
        // Sample all 8 data bits at their midpoints, each one bit duration apart.
        // After the 8 data bits, sample the HIGH stop bit.
        // Then wait up to 8.192 ms for the next HIGH-to-LOW transition
        // (the next byte's start bit is a LOW bit).


        
        // Save interrupt state and disable interrupts for accurate timing.
        previousInterruptState = SREG;
        cli();  
        
        
        // Configure Timer1 for 16 MHz counting.
        
        TCCR1A = 0;
        TCCR1B = 0;
        TIMSK1 = 0;
    
        TCNT1 = 0;
    
        TIFR1 = _BV(TOV1);
    
        TCCR1B = _BV(CS10);
        
        
        escBootloaderResponseFramesWereValid = true;
        
        
        
        grabAByteFromEscResponse = true;
        
        grabbingResponseFromBootloaderOfEscWaitingForGrabbingAByteFromEscResponse = true;                                    
    }
    
    
    
    
    
    
    
    if (grabAByteFromEscResponse == true)
    {
        grabAByteFromEscResponse = false;
        
        
        receivedEscResponseByte = 0;
        
        
        waitForStartBitOfEscResponse = true;
        
        listeningForEscResponseWaitingForGrabbingEscStartBit = true;                             
    }
    
    
    
    
    
    
    
    if (waitForStartBitOfEscResponse == true)
    {
        waitForStartBitOfEscResponse = false;
        
        
        
    
    
        // Wait up to approximately 230 milliseconds for the ESC's first response byte.
    
        receiveEscResponseStartBitTimeoutOverflowCount = 0;
        
        TIFR1 = _BV(TOV1); //clears Timer1's overflow flag.
    
        
        
        
        while ((PINB & _BV(PB2)) != 0 && receiveEscResponseStartBitTimeoutOverflowCount < 59) // Keep waiting while D51 is HIGH and timeout hasn't expired. - D51 turning to LOW marks when ESC has begun its response
        {
            if ((TIFR1 & _BV(TOV1)) != 0)  // Check whether Timer1 has completed one full count cycle. a full count cycle = a timer1 overflow or .004 seconds
            {
                TIFR1 = _BV(TOV1);  // Clear the Timer1 overflow flag so another overflow can be detected.
                
                receiveEscResponseStartBitTimeoutOverflowCount = receiveEscResponseStartBitTimeoutOverflowCount + 1;
            }
        }
        
        
        
        // CAPTURE THE TIMER IMMEDIATELY AFTER DETECTING LOW.
        escResponseStartBitDetectedAt = TCNT1;
        
        
        
        
        escBootloaderResponseTimedOut = false;
        
        
        if (receiveEscResponseStartBitTimeoutOverflowCount == 59)  // If D51 is still HIGH, the ESC never started transmitting.
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;
            
            
            Serial.print(F("signal line was in high state for a long time and timed out\n"));   
            
            escBootloaderResponseTimedOut = true;                                             
        }
        
        
        
        waitingForEscStartBitCompleted = true;                                 
    }
    
    
    
    
    
    
    
    if (listeningForEscResponseWaitingForGrabbingEscStartBit == true && waitingForEscStartBitCompleted == true)
    {
        listeningForEscResponseWaitingForGrabbingEscStartBit = false;
        
        waitingForEscStartBitCompleted = false;
        
        
        if (escBootloaderResponseTimedOut == false)
        {
            grabRemainderOfEscStartBitAndValidateStartBitDuration = true;
            
            grabbingAByteOfEscResponseWaitingForGrabbingAndValidatingRestOfStartBitDuration = true;                               
        }   
        
        if (escBootloaderResponseTimedOut == true)
        {
            Serial.print(F("esc bootloader did not respond for 250ms.\n")); 
            Serial.print(F("- assuming he did not get our message correctly.\n"));  
            
            
            // Stop Timer1.
    
            TCCR1B = 0;
            
            
            escBootloaderResponseFramesWereValid = false; 
            
            
            grabbingAByteFromEscResponseCompleted = true;                             
        }                                                      
    }
    
    
    
    
    
    
    
    if (grabRemainderOfEscStartBitAndValidateStartBitDuration == true)
    {
        grabRemainderOfEscStartBitAndValidateStartBitDuration = false;
        
        
        // Schedule the center of the first start bit.
    
        bitTimeTarget = escResponseStartBitDetectedAt + 417;

        while ((int16_t)(TCNT1 - bitTimeTarget) < 0) //waits till center point of start bit standard UART duration before we read its value
        {
        }


        // Verify that the start bit is LOW. (idle was high by default when ESC is not responding)

        if ((PINB & _BV(PB2)) != 0)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;
            
            
            Serial.print(F("esc bootloader start bit midpoint check said line was HIGH...!\n"));  
            Serial.print(F("this is bad because at this moment we were supposed to be just verifying\n")); 
            Serial.print(F("our receiving code is at the midpoint of the start of the opening low bit\n"));
            Serial.print(F("which would make the reading at this moment a low reading if things are working right here\n"));
            
            escBootloaderResponseFramesWereValid = false;
        }    
        
        
        grabbingAndValidatingRestOfStartBitCompleted = true;                                                           
    }
    
    
    
    
    
    
    
    if (grabbingAByteOfEscResponseWaitingForGrabbingAndValidatingRestOfStartBitDuration == true && grabbingAndValidatingRestOfStartBitCompleted == true)
    {
        grabbingAByteOfEscResponseWaitingForGrabbingAndValidatingRestOfStartBitDuration = false;
        
        grabbingAndValidatingRestOfStartBitCompleted = false;
        
        
        
        if (escBootloaderResponseFramesWereValid == true)
        {
            // Wait for the remainder of the start bit.

            bitTimeTarget = bitTimeTarget + 417;

            while ((int16_t)(TCNT1 - bitTimeTarget) < 0)
            {
            } 
            
            
            bitTimeRemainder = 0;
        
        
            
            // Schedule the center of the first data bit.
    
            bitTimeTarget = escResponseStartBitDetectedAt + 1251;    
            
            
            grabEightDataBits = true;
            
            grabbingAByteOfEscResponseWaitingForGrabbingEightDataBits = true;                                    
        }    
        
        
        if (escBootloaderResponseFramesWereValid == false)
        {
             // Restore the previous interrupt state.
            SREG = previousInterruptState;
            
            
            Serial.print(F("esc bootloader start bit was a false positive - did not last a full bit duration!\n"));  
            
            
            // Stop Timer1.
    
            TCCR1B = 0;
    
    
            
            
            escBootloaderResponseFramesWereValid = false;
            
    
            grabbingAByteFromEscResponseCompleted = true;                                               
        }                                                                            
    }
    
    
    
    
    
    
    
    if (grabEightDataBits == true)
    {
        grabEightDataBits = false;
        
        
        receivedEscResponseBitCount = 0;
        
        // Receive all eight UART data bits (a full byte response from ESC), least significant bit first.
    
        while (receivedEscResponseBitCount < 8)
        {
            while ((int16_t)(TCNT1 - bitTimeTarget) < 0) //waits till midpoint of bit standard duration before sampling what that data bit is
            {
            }


            if ((PINB & _BV(PB2)) != 0) //if D51 pin reads high, mark high in the byte for this bit location - otherwise leave it as default of 0/LOW
            {
                receivedEscResponseByte = receivedEscResponseByte | (1 << receivedEscResponseBitCount);
            }


            receivedEscResponseBitCount = receivedEscResponseBitCount + 1;


            // Schedule the next bit midpoint.

            bitTimeTarget = bitTimeTarget + 833;

            bitTimeRemainder = bitTimeRemainder + 1;

            if (bitTimeRemainder >= 3)
            {
                bitTimeTarget = bitTimeTarget + 1;

                bitTimeRemainder = 0;
            }
        }



        // Check the stop bit that comes after those last 8 bits (a byte) of data we just got

        while ((int16_t)(TCNT1 - bitTimeTarget) < 0) //let last of the bits counter wind down to expected midpoint of stop bit
        {
        }


        if ((PINB & _BV(PB2)) != 0) //if D51 is high it means this is the stop byte
        {
            escBootloaderResponse[receivedEscResponseByteCount] = receivedEscResponseByte;

            receivedEscResponseByteCount = receivedEscResponseByteCount + 1;
        }
        else
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;
            
            
            Serial.print(F("esc bootloader response's end bit midpoint of bit duration check\n"));
            Serial.print(F("said line was low when it was supposed to be high (end bits are high signal)...\n"));  
            Serial.print(F("so we believe our timing is off or something went wrong.........\n")); 
        
            escBootloaderResponseFramesWereValid = false;
        }    
        
        
        
        grabbingEightDataBitsCompleted = true;                  
    }
    
    
    
    
    
    
    
    if (grabbingAByteOfEscResponseWaitingForGrabbingEightDataBits == true && grabbingEightDataBitsCompleted == true)
    {
        grabbingAByteOfEscResponseWaitingForGrabbingEightDataBits = false;
        
        grabbingEightDataBitsCompleted = false;
        
        
        
        grabbingAByteFromEscResponseCompleted = true;                    
    }
    
    
    
    
    
    
    
    if (grabbingResponseFromBootloaderOfEscWaitingForGrabbingAByteFromEscResponse == true && grabbingAByteFromEscResponseCompleted == true)
    {
        grabbingResponseFromBootloaderOfEscWaitingForGrabbingAByteFromEscResponse = false;
        
        grabbingAByteFromEscResponseCompleted = false;
        
        
        if (escBootloaderResponseFramesWereValid == true)
        {
            if (receivedEscResponseByteCount < escBootloaderResponseExpectedByteCount)
            {
                grabAByteFromEscResponse = true;
                
                grabbingResponseFromBootloaderOfEscWaitingForGrabbingAByteFromEscResponse = true;                             
            } 
            
            if (receivedEscResponseByteCount >= escBootloaderResponseExpectedByteCount)
            {
                listeningForEscResponseCompleted = true;                              
            }                                           
        } 
        
        if (escBootloaderResponseFramesWereValid == false)
        {
            listeningForEscResponseCompleted = true;                                         
        }                                                                             
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForListeningForEscResponseForGrabbingResponseOfBootloaderOfEsc == true && listeningForEscResponseCompleted == true)
    {
        flashNewHexToEscWaitingForListeningForEscResponseForGrabbingResponseOfBootloaderOfEsc = false;
        
        listeningForEscResponseCompleted = false;
        
        
        if (escBootloaderResponseFramesWereValid == true)
        {
            verifyThatBootloaderResponseWasAValidResponse = true;
            
            flashNewHexToEscWaitingForVerifyingThatBootloaderResponseWasAValidResponse = true;                                          
        } 
        
        if (escBootloaderResponseFramesWereValid == false)
        {
            Serial.print(F("Retrying ESC firmware update since ESC failed to respond accurately so far...\n"));      
        
        
            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;
            
            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;                                         
        }                                                                                           
    }
    
    
    
    
    
    
    
    if (verifyThatBootloaderResponseWasAValidResponse == true)
    {
        verifyThatBootloaderResponseWasAValidResponse = false;
    
    
        Serial.print(F("verifying that the bootloader response was a valid response.\n"));
    
    
        escBootloaderResponseMessageWasCorrect = false;
    
    
        if (flashNewHexToEscWaitingForVerifyingThatBootloaderResponseWasAValidResponse == true)
        {
            if (escBootloaderResponse[0] == 0x34 && escBootloaderResponse[1] == 0x37 && escBootloaderResponse[2] == 0x31 && escBootloaderResponse[3] == 0x64)
            {
                escBootloaderResponseMessageWasCorrect = true;
            }
        }
    
    
        if (flashNewHexToEscWaitingForVerifyingThatSetAddressCommandBootloaderResponseWasAValidResponse == true)
        {
            if (escBootloaderResponse[0] == 0x30)
            {
                escBootloaderResponseMessageWasCorrect = true;
            }
        }
    
    
        if (flashNewHexToEscWaitingForVerifyingThatSetBufferCommandBootloaderResponseWasAValidResponse == true)
        {
            if (escBootloaderResponse[0] == 0x30)
            {
                escBootloaderResponseMessageWasCorrect = true;
            }
        }
    
    
        if (flashNewHexToEscWaitingForVerifyingThatProgramFlashCommandBootloaderResponseWasAValidResponse == true)
        {
            if (escBootloaderResponse[0] == 0x30)
            {
                escBootloaderResponseMessageWasCorrect = true;
            }
        }
    
    
        verifyingEscResponseWasValidCompleted = true;
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForVerifyingThatBootloaderResponseWasAValidResponse == true && verifyingEscResponseWasValidCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingThatBootloaderResponseWasAValidResponse = false;
    
        verifyingEscResponseWasValidCompleted = false;
    
    
        if (escBootloaderResponseMessageWasCorrect == true)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;
    
    
            Serial.print(F("esc bootloader full ascii response of 471d was successfully received!\n"));
        
            Serial.print(F("esc bootloader handshake succeeed\n"));
            
            
            printTheBootloaderResponseMessage = true;

            flashNewHexToEscWaitingForPrintingTheBootloaderResponseMessage = true;
        }
    
    
        if (escBootloaderResponseMessageWasCorrect == false)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;
    
    
            Serial.print(F("ESC bootloader response was not the expected response.\n"));
    
            Serial.print(F("Received response byte(s): "));
    
            countNum = 0;
    
            while (countNum < receivedEscResponseByteCount)
            {
                Serial.print(escBootloaderResponse[countNum], HEX);
                Serial.print(F(" "));
    
                countNum = countNum + 1;
            }
    
            Serial.println();
    
            
    
            Serial.print(F("Retrying ESC firmware update because ESC failed to respond correctly.\n"));
            
            
            
            
            
    
            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;
    
            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;
        }
    }
    
    
    
    

    
    
    
    
    
    
    
    if (printTheBootloaderResponseMessage == true)
    {
        printTheBootloaderResponseMessage = false;
        
        
        Serial.print(F("here was the bootloader response message to our handshake request\n"));
        
        
        countNum = 0;

        while (countNum < 9)
        {
            Serial.print(escBootloaderResponse[countNum]);
            Serial.print(F(" "));
        
            countNum = countNum + 1;
        }
        
        Serial.print(F("\n")); 
        
        
        countNum = 0;

        while (countNum < 9)
        {
            Serial.print(escBootloaderResponse[countNum], HEX);
            Serial.print(F(" "));
        
            countNum = countNum + 1;
        }
        
        Serial.print(F("\n"));    
        
        
        
        printingTheBootloaderReponseMessageCompleted = true;                                    
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForPrintingTheBootloaderResponseMessage == true && printingTheBootloaderReponseMessageCompleted == true)
    {
        flashNewHexToEscWaitingForPrintingTheBootloaderResponseMessage = false;
        
        printingTheBootloaderReponseMessageCompleted = false;
        
        
        
        
        Serial.print(F("launch FlashESCFirmwareOntoESC.exe on desktop to send us the hex file...\n")); 
        
        
        delay(100); //gives time for bootloader to send its 0x30 success command it sends 
                    //us right after handshake to mark it entering its command receviing loop...
        
        
        
        seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;
        
        flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;                                                              
    }
    
    
    
    
    
    
    
    if (seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs == true)
    {
        seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = false;
        
        
        
        someDataWasInUsbBuffer = false;
        
        
        while (Serial.available() > 0)
        {
            someDataWasInUsbBuffer = true;
            
            
            incomingCharacter = Serial.read();
        
            if (incomingCharacter == '\n')
            {
                incomingUSBMessage[incomingUSBMessagePosition] = '\0';
                
                incomingUSBMessageString = incomingUSBMessage;
                
                Serial.print(F("Desktop sent Arduino this message: "));
                Serial.print(incomingUSBMessageString);
                Serial.println(F("\n"));
                
                incomingUSBMessagePosition = 0;
                
                
                
                break;
            }
            
            if (incomingCharacter != '\n')
            {
                if (incomingUSBMessagePosition < 63)
                {
                    incomingUSBMessage[incomingUSBMessagePosition] = incomingCharacter;
        
                    incomingUSBMessagePosition = incomingUSBMessagePosition + 1;
                }
                
                if (incomingUSBMessagePosition >= 63)
                {
                    incomingUSBMessagePosition = 0;
                }
            }
        }  
        
        
        
        readyForHexCheckCompleted = true;                                           
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs == true && readyForHexCheckCompleted == true)
    {
        flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = false;
        
        readyForHexCheckCompleted = false;
        
        
        if (someDataWasInUsbBuffer == true)
        {
            Serial.println(F("Arduino is now checking whether the message matches Ready for Hex?"));
        
        
            if (incomingUSBMessageString == "Ready for Hex?")
            {
                Serial.print(F("yes, this message did say ready for hex so we will output ready response to it!\n"));
                
                Serial.print(F("READY\n")); 
                
                attemptToGrabChunkOfHexFileFromUsb = true;
                
                flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = true;
            } 
            
            if (incomingUSBMessageString != "Ready for Hex?")
            {
                Serial.print(F("this incoming message from desktop was not - ready for hex...\n"));
                
                
                seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;
            
                flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true; 
            }                                 
        }
        
        if (someDataWasInUsbBuffer == false)
        {
            if (failedUsbChecksCount >= 1000)
            {
                failedUsbChecksCount = 0;
                
                //Serial.print(F("there was no data in the receive usb buffer on this check...\n"));                         
            } 
            
            failedUsbChecksCount = failedUsbChecksCount + 1;
                
                
            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;
        
            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;                            
        }                                                                         
    }
    
    
    
    
    
    
    
    if (attemptToGrabChunkOfHexFileFromUsb == true)
    {
        attemptToGrabChunkOfHexFileFromUsb = false;
        
    
        someDataWasInUsbBuffer = false;
        
        endLineWasHitInBuffer = false;
        
        
        

        while (Serial.available() > 0)
        {
            if (incomingHexDataBufferPosition >= 32)
            {
                break;
            }
            
            someDataWasInUsbBuffer = true;
            
            
            
            incomingCharacter = Serial.read();
            
            
            
            
            
            if (incomingCharacter != '\n')
            {
                currentCharacterMatchedAnExtraReadyForHexMessage = false;
                
                
                if (incomingLineCouldBeAnExtraReadyForHexMessage == true)
                {
                    if (incomingCharacter == readyForHexMessage[anExtraReadyForHexMessageMatchPosition])
                    {
                        currentCharacterMatchedAnExtraReadyForHexMessage = true;
            
                        anExtraReadyForHexMessageMatchPosition = anExtraReadyForHexMessageMatchPosition + 1;
                    }
            
                    if (currentCharacterMatchedAnExtraReadyForHexMessage == false)
                    {
                        incomingLineCouldBeAnExtraReadyForHexMessage = false;
                    }
                }
            }
            
            if (incomingCharacter == '\n')
            {
                currentLineWasAnExtraReadyForHexMessage = false;
                
                if (incomingLineCouldBeAnExtraReadyForHexMessage == true && anExtraReadyForHexMessageMatchPosition == 14)
                {
                    currentLineWasAnExtraReadyForHexMessage = true;
                    
                    if (hexRecordReceptionHasBegun == true)
                    {
                        desktopRequestedProtocolRestart = true;
                    }
                    
                    
                    if (hexRecordReceptionHasBegun == false)
                    {
                        extraReadyForHexMessagesReceivedBeforeHexRecord = extraReadyForHexMessagesReceivedBeforeHexRecord + 1;
                    
                        if (extraReadyForHexMessagesReceivedBeforeHexRecord >= 3)
                        {
                            desktopRequestedProtocolRestart = true;
                        }
                    }
                }
            
                anExtraReadyForHexMessageMatchPosition = 0;
            
                incomingLineCouldBeAnExtraReadyForHexMessage = true;
            }
            
            
            
            
            
            

        
            if (incomingCharacter == '\n')
            {
                incomingHexDataChunk[incomingHexDataBufferPosition] = incomingCharacter;

                incomingHexDataBufferPosition = incomingHexDataBufferPosition + 1;
                
                
                totalCharactersInIncomingHexDataChunk = incomingHexDataBufferPosition;
                
                
                incomingHexDataChunk[incomingHexDataBufferPosition] = '\0';
                
                incomingUSBMessageString = incomingHexDataChunk;
                
                
                
                endLineWasHitInBuffer = true;
                
                
                
                
                if (currentLineWasAnExtraReadyForHexMessage == true && hexRecordReceptionHasBegun == false)
                {
                    incomingHexDataBufferPosition = 0;
                
                    totalCharactersInIncomingHexDataChunk = 0;                                 
                }
            }
            
            if (incomingCharacter != '\n')
            {
                if (incomingHexDataBufferPosition < 32)
                {
                    incomingHexDataChunk[incomingHexDataBufferPosition] = incomingCharacter;

                    incomingHexDataBufferPosition = incomingHexDataBufferPosition + 1;
                    
                    incomingHexDataChunk[incomingHexDataBufferPosition] = '\0';
                    
                    
                    incomingUSBMessageString = incomingHexDataChunk;
                    
                    
                    totalCharactersInIncomingHexDataChunk = incomingHexDataBufferPosition;
                }
            }
        }  
        
        
        
        

        
        attemptToGrabChunkOfHexFileCompleted = true;  
    }
        
        
        
        
    
    
    
    
    if (flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile == true && attemptToGrabChunkOfHexFileCompleted == true)
    {
        flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = false;
        
        attemptToGrabChunkOfHexFileCompleted = false;
        
        
        if (someDataWasInUsbBuffer == true)
        {
            if (desktopRequestedProtocolRestart == true)
            {
                feedPacketIntoHexRecordArray = true;
            
                flashNewHexToEscWaitingForFeedingPacketIntoHexRecordArray = true;
            }
            
            
            if (incomingHexDataBufferPosition < 32 && desktopRequestedProtocolRestart == false)
            {
                if (rereadHexDataAttempts < 200)
                {
                    if (rereadHexDataAttempts == 50 | rereadHexDataAttempts == 150)
                    {
                        Serial.print(F("rereadHexDataAttempts: "));  
                        Serial.print(rereadHexDataAttempts); 
                        Serial.print(F("(of 200 before we give up trying...\n")); 
                        Serial.print(F("while trying to read in hex record data we pulled in under\n"));  
                        Serial.print(F("32 bytes from usb buffer so far and what we did pull in\n"));     
                        Serial.print(F("did not contain an endline character - so looking to try\n"));   
                        Serial.print(F("to pull in more data...\n"));   
                        Serial.print(F("what we have pulled in so far: incomingUSBMessageString: \n"));
                        Serial.print(incomingUSBMessageString);
                        Serial.print(F("\n"));                
                    }
                    
                    delay(100);
                    
                    attemptToGrabChunkOfHexFileFromUsb = true;
        
                    flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = true;                      
                }  
                
                if (rereadHexDataAttempts >= 200)
                {     
                    rereadHexDataAttempts = 0;  
                    
                    
                    Serial.print(F("we tried 2000 times to find a valid expected hex record chunk\n")); 
                    Serial.print(F("and our checks failed - so just returning to waiting for\n"));
                    Serial.print(F("desktop to ask us if we are ready for hex...\n"));
                    
                    
                    seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;
    
                    flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true; 
                }      
                
                rereadHexDataAttempts = rereadHexDataAttempts + 1;  
            }                   
              
            
            if (incomingHexDataBufferPosition >= 32)
            {         
                Serial.print(F("we grabbed some data from usb assuming it is hex record data...\n"));
                
                
                rereadHexDataAttempts = 0;
                
                
                incomingHexDataBufferPosition = 0;
                
                
                whereWeLeftOffProcessingIncomingHexDataBuffer = 0;
                
                
                
                feedPacketIntoHexRecordArray = true;
                
                flashNewHexToEscWaitingForFeedingPacketIntoHexRecordArray = true;        
            }                 
        }
        
        if (someDataWasInUsbBuffer == false)
        {
            attemptToGrabChunkOfHexFileFromUsb = true;
            
            flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = true;                           
        }                                                       
    }
    
    
    
    
    
    
    
    if (feedPacketIntoHexRecordArray == true)
    {
        feedPacketIntoHexRecordArray = false;
        
        
        performPreliminaryHexRecordValidationCheck = true;
        
        feedingHexRecordPacketIntoArrayWaitingForPreliminaryHexRecordValidationCheck = true;
    }
    
    
    
    
    
    
    
    if (performPreliminaryHexRecordValidationCheck == true)
    {
        performPreliminaryHexRecordValidationCheck = false;
        
        
        
        if (desktopRequestedProtocolRestart == false)
        {
            continueWithPreliminaryValidationCheck = true;                                
        }
        
        if (desktopRequestedProtocolRestart == true)
        {
            preliminaryValidationOfMessageCheckCompleted = true;                                
        }
    }
    
    
    
    
    
    
    
    if (continueWithPreliminaryValidationCheck == true)
    {
        continueWithPreliminaryValidationCheck = false;
        
        
                                            
        hexRecordFeedingProcessCanResume = false;
        
        
        startingFreshHexRecordProcess = false;
        
        if (hexRecordCount == 0)
        {
            startingFreshHexRecordProcess = true;                   
        }
        
        
        if (startingFreshHexRecordProcess == true)
        {
            if (whereWeLeftOffProcessingIncomingHexDataBuffer < totalCharactersInIncomingHexDataChunk)
            {
                someString = incomingHexDataChunk[whereWeLeftOffProcessingIncomingHexDataBuffer];
            
                if (someString == ":")
                {
                    Serial.print(F("we have confirmed we are dealing with a fresh hex record and that\n"));
                    Serial.print(F("it starts with a colon - so it is most likely non-corrupt\n"));
            
                    hexRecordFeedingProcessCanResume = true;
                }
            
                if (someString != ":")
                {
                    Serial.print(F("on this usb read, we were expecting to be getting a fresh hex record\n"));
                    Serial.print(F("but instead got a usb reading that did not start with a colon...\n"));
                }
            }
            
            if (whereWeLeftOffProcessingIncomingHexDataBuffer >= totalCharactersInIncomingHexDataChunk)
            {
                hexRecordFeedingProcessCanResume = true;
            }                               
        }
        
        if (startingFreshHexRecordProcess == false)
        {
            Serial.print(F("we are not reading for a fresh hex record but a secondary half of one so this\n"));                               
            Serial.print(F("pass will not begin with a colon and so could be anything - if its a message\n"));
            Serial.print(F("other than the back half of a hex record we'll catch that later but letting it proceed\n"));
            Serial.print(F("for now...\n"));
            
            
            hexRecordFeedingProcessCanResume = true;
        }
        
        
        
        preliminaryValidationOfMessageCheckCompleted = true;                                               
    }
    
    
    
    
    
    
    
    if (feedingHexRecordPacketIntoArrayWaitingForPreliminaryHexRecordValidationCheck == true && preliminaryValidationOfMessageCheckCompleted == true)
    {
        feedingHexRecordPacketIntoArrayWaitingForPreliminaryHexRecordValidationCheck = false;
        
        preliminaryValidationOfMessageCheckCompleted = false;
        
        
        if (desktopRequestedProtocolRestart == false)
        {
            if (hexRecordFeedingProcessCanResume == true)
            {
                proceedWithHexRecordProcessingSteps = true;                                    
            } 
    
            if (hexRecordFeedingProcessCanResume == false)
            {
                attemptToGrabChunkOfHexFileFromUsb = true;
    
                flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = true;                                      
            }
        }
    
    
        if (desktopRequestedProtocolRestart == true)
        {
            desktopRequestedProtocolRestart = false;
            
            
            hexRecordCount = 0;
    
            hexRecordReceptionHasBegun = false;
    
            fullHexRecordReadyForProcessing = false;
    
            incomingHexDataBufferPosition = 0;
            
            whereWeLeftOffProcessingIncomingHexDataBuffer = 0;
            
            incomingUSBMessageString = "";
            
            rereadHexDataAttempts = 0;
            
            extraReadyForHexMessagesReceivedBeforeHexRecord = 0;
            
            
            anExtraReadyForHexMessageMatchPosition = 0;
            incomingLineCouldBeAnExtraReadyForHexMessage = true;
            currentCharacterMatchedAnExtraReadyForHexMessage = false;
            currentLineWasAnExtraReadyForHexMessage = false;
            
            
            
            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }                                                                              
    }
    
    
    
    
    
    
    
    if (proceedWithHexRecordProcessingSteps == true)
    {
        proceedWithHexRecordProcessingSteps = false;
        
        
        
        Serial.print(F("feeding packet of data we received from desktop into hex record array\n"));
        
        
        
        fullHexRecordReadyForProcessing = false;
        
        
        countNum = whereWeLeftOffProcessingIncomingHexDataBuffer;
        
        Serial.print(F("whereWeLeftOffProcessingIncomingHexDataBuffer: "));
        Serial.print(whereWeLeftOffProcessingIncomingHexDataBuffer);
        Serial.print(F("\n"));
        
        
        while (countNum < totalCharactersInIncomingHexDataChunk)
        {
            incomingCharacter = incomingHexDataChunk[countNum];
            
            if (incomingCharacter != '\n')
            {
                hexRecord[hexRecordCount] = incomingHexDataChunk[countNum];
                
                hexRecordCount = hexRecordCount + 1;
                
                countNum = countNum + 1;   
                
                whereWeLeftOffProcessingIncomingHexDataBuffer = countNum;               
            }
            
            
            if (incomingCharacter == '\n')
            {
                hexRecord[hexRecordCount] = incomingHexDataChunk[countNum];
            
                totalHexRecordSize = hexRecordCount;
                
                
                
                hexRecordCount = 0;
                
                whereWeLeftOffProcessingIncomingHexDataBuffer = countNum + 1;
                
                countNum = totalCharactersInIncomingHexDataChunk;
                
                
                hexRecordReceptionHasBegun = true;
                
                
                fullHexRecordReadyForProcessing = true;
            }
        }   
        
        
        
        
        feedingPacketIntoArrayCompleted = true;                                         
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForFeedingPacketIntoHexRecordArray == true && feedingPacketIntoArrayCompleted == true)
    {
        flashNewHexToEscWaitingForFeedingPacketIntoHexRecordArray = false;
        
        feedingPacketIntoArrayCompleted = false;
        
        
        if (fullHexRecordReadyForProcessing == true)
        {
            Serial.print(F("full hex record from desktop is ready to be processed by arduino\n"));
            Serial.print(F("since it has an endline meaning its a full record\n"));
            
            
            Serial.print(F("Complete HEX record received from desktop: "));
                
            Serial.print(hexRecord);
            
            Serial.println();
            
            
            //:100000000C945C000C946E000C946E000C946E00A4
            //: = start
            //10 = byte count - 16 data bytes
            //0000 = Destination address
            //00 = record type = data record
            //0C945C... = data - actual machine code but in ascii format
            //A4 = checksum = record validation
            
            verifyHexRecordBeginsWithAColon = true;
            
            flashNewHexToEscWaitingToVerifyThatHexRecordBeginsWithAColon = true;                                    
        }
        
        if (fullHexRecordReadyForProcessing == false)
        {
            Serial.print(F("No complete HEX record remaining in current packet.\n"));
            Serial.print(F("and we say this because we did not yet see an endline character\n"));
            
            
            Serial.print(F("Complete HEX record received from desktop: "));
            
            hexRecord[hexRecordCount] = '\0';
            
            Serial.print(hexRecord);
            
            Serial.println();
            
            
            Serial.print(F("Requesting the next 32-byte packet from desktop.\n"));
            
            
            Serial.print(F("PACKET RECEIVED\n"));
            
            
            attemptToGrabChunkOfHexFileFromUsb = true;
            
            flashNewHexToEscWaitingForAttemptToGrabChunkOfHexFile = true;                                    
        }                                                              
    }
    
    
    
    
    
    
    
    if (verifyHexRecordBeginsWithAColon == true)
    {
        verifyHexRecordBeginsWithAColon = false;
        
        
        
        Serial.print(F("Complete HEX record received from desktop: "));
                
        Serial.print(hexRecord);
        
        Serial.println();
        
        
        
        Serial.print(F("verifying hex record begins with a colon\n"));
        
        
        
        hexRecordBeginsWithColon = false;
        
        
        if (hexRecord[0] == ':')
        {
            hexRecordBeginsWithColon = true;
        }  
        
        
        verifyingHexRecordBeginsWithColonCompleted = true;                                  
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingToVerifyThatHexRecordBeginsWithAColon == true && verifyingHexRecordBeginsWithColonCompleted == true)
    {
        flashNewHexToEscWaitingToVerifyThatHexRecordBeginsWithAColon = false;
        
        verifyingHexRecordBeginsWithColonCompleted = false;
        
        
        if (hexRecordBeginsWithColon == true)
        {
            Serial.print(F("hex record confirmed to have begun with a colon!\n"));
            
            
            verifyHexRecordByteCountCharactersAreHexadecimal = true;

            flashNewHexToEscWaitingForVerifyingThatHexRecordByteCountCharactersAreHexadecimal = true;                              
        } 
        
        if (hexRecordBeginsWithColon == false)
        {
            Serial.print(F("Hex Record Did Not Begin With Colon\n"));                             
            Serial.print(F("hex record was therefore corrupt - closing down\n"));
            Serial.print(F("going back to spam checking for desktop app to say - READY FOR HEX?\n"));
            
            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();
            
                          
            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;
        
            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;  
        }                                                                 
    }
    
    
    
    
    
    
    
    if (verifyHexRecordByteCountCharactersAreHexadecimal == true)
    {
        verifyHexRecordByteCountCharactersAreHexadecimal = false;


        hexRecordByteCountCharactersAreHexadecimal = false;


        if ((hexRecord[1] >= '0' && hexRecord[1] <= '9') || (hexRecord[1] >= 'A' && hexRecord[1] <= 'F') || (hexRecord[1] >= 'a' && hexRecord[1] <= 'f'))
        {
            if ((hexRecord[2] >= '0' && hexRecord[2] <= '9') || (hexRecord[2] >= 'A' && hexRecord[2] <= 'F') || (hexRecord[2] >= 'a' && hexRecord[2] <= 'f'))
            {
                hexRecordByteCountCharactersAreHexadecimal = true;
            }
        }
        
        
        verifyingHexRecordByteCountCharactersAreHexadecimalCompleted = true;                                  
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForVerifyingThatHexRecordByteCountCharactersAreHexadecimal == true && verifyingHexRecordByteCountCharactersAreHexadecimalCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingThatHexRecordByteCountCharactersAreHexadecimal = false;

        verifyingHexRecordByteCountCharactersAreHexadecimalCompleted = false;


        if (hexRecordByteCountCharactersAreHexadecimal == true)
        {
            convertHexRecordByteCountFromAsciiToANumber = true;

            flashNewHexToEscWaitingForConvertingHexRecordByteCountFromAsciiToANumber = true;                             
        } 

        if (hexRecordByteCountCharactersAreHexadecimal == false)
        {
            Serial.print(F("Hex Record Byte Count Characters Were Not Valid Hexadecimal Characters\n"));                             
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));
            
            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();
            
            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;  
        }                                                                 
    }






    
    if (convertHexRecordByteCountFromAsciiToANumber == true)
    {
        convertHexRecordByteCountFromAsciiToANumber = false;


        hexRecordByteCountConversionSucceeded = false;

        firstHexRecordByteCountCharacterConvertedSuccessfully = false;
        secondHexRecordByteCountCharacterConvertedSuccessfully = false;


        if (hexRecord[1] >= '0' && hexRecord[1] <= '9')
        {
            firstHexRecordByteCountCharacterNumericValue = hexRecord[1] - '0';

            firstHexRecordByteCountCharacterConvertedSuccessfully = true;
        }


        if (hexRecord[1] >= 'A' && hexRecord[1] <= 'F')
        {
            firstHexRecordByteCountCharacterNumericValue = hexRecord[1] - 'A' + 10;

            firstHexRecordByteCountCharacterConvertedSuccessfully = true;
        }


        if (hexRecord[1] >= 'a' && hexRecord[1] <= 'f')
        {
            firstHexRecordByteCountCharacterNumericValue = hexRecord[1] - 'a' + 10;

            firstHexRecordByteCountCharacterConvertedSuccessfully = true;
        }


        if (hexRecord[2] >= '0' && hexRecord[2] <= '9')
        {
            secondHexRecordByteCountCharacterNumericValue = hexRecord[2] - '0';

            secondHexRecordByteCountCharacterConvertedSuccessfully = true;
        }


        if (hexRecord[2] >= 'A' && hexRecord[2] <= 'F')
        {
            secondHexRecordByteCountCharacterNumericValue = hexRecord[2] - 'A' + 10;

            secondHexRecordByteCountCharacterConvertedSuccessfully = true;
        }


        if (hexRecord[2] >= 'a' && hexRecord[2] <= 'f')
        {
            secondHexRecordByteCountCharacterNumericValue = hexRecord[2] - 'a' + 10;

            secondHexRecordByteCountCharacterConvertedSuccessfully = true;
        }


        if (firstHexRecordByteCountCharacterConvertedSuccessfully == true && secondHexRecordByteCountCharacterConvertedSuccessfully == true)
        {
            hexRecordByteCount = (firstHexRecordByteCountCharacterNumericValue * 16) + secondHexRecordByteCountCharacterNumericValue;

            hexRecordByteCountConversionSucceeded = true;
        }


        convertingHexRecordByteCountFromAsciiToANumberCompleted = true;
    }
    






    if (flashNewHexToEscWaitingForConvertingHexRecordByteCountFromAsciiToANumber == true && convertingHexRecordByteCountFromAsciiToANumberCompleted == true)
    {
        flashNewHexToEscWaitingForConvertingHexRecordByteCountFromAsciiToANumber = false;

        convertingHexRecordByteCountFromAsciiToANumberCompleted = false;


        if (hexRecordByteCountConversionSucceeded == true)
        {
            verifyHexRecordHasExpectedNumberOfCharacters = true;

            flashNewHexToEscWaitingForVerifyingHexRecordHasExpectedNumberOfCharacters = true;
        }


        if (hexRecordByteCountConversionSucceeded == false)
        {
            Serial.print(F("Hex Record Byte Count Could Not Be Converted Into A Number\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));
            
            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();

            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }
    






    if (verifyHexRecordHasExpectedNumberOfCharacters == true)
    {
        verifyHexRecordHasExpectedNumberOfCharacters = false;


        hexRecordHasExpectedNumberOfCharacters = false;


        expectedHexRecordCharacterCount = 11 + (hexRecordByteCount * 2);


        if (totalHexRecordSize == expectedHexRecordCharacterCount)
        {
            hexRecordHasExpectedNumberOfCharacters = true;
        }


        if (totalHexRecordSize == expectedHexRecordCharacterCount + 1 && hexRecord[totalHexRecordSize - 1] == '\r')
        {
            hexRecordHasExpectedNumberOfCharacters = true;
        }


        verifyingHexRecordHasExpectedNumberOfCharactersCompleted = true;
    }
    






    if (flashNewHexToEscWaitingForVerifyingHexRecordHasExpectedNumberOfCharacters == true && verifyingHexRecordHasExpectedNumberOfCharactersCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingHexRecordHasExpectedNumberOfCharacters = false;

        verifyingHexRecordHasExpectedNumberOfCharactersCompleted = false;


        if (hexRecordHasExpectedNumberOfCharacters == true)
        {
            verifyHexRecordAddressCharactersAreHexadecimal = true;

            flashNewHexToEscWaitingForVerifyingHexRecordAddressCharactersAreHexadecimal = true;
        }


        if (hexRecordHasExpectedNumberOfCharacters == false)
        {
            Serial.print(F("Hex Record Did Not Contain The Expected Number Of Characters\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));
            
            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();
            
            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }
    






    if (verifyHexRecordAddressCharactersAreHexadecimal == true)
    {
        verifyHexRecordAddressCharactersAreHexadecimal = false;

        
        
        //:100000000C945C000C946E000C946E000C946E00A4
        //: = start
        //10 = byte count - 16 data bytes
        //0000 = Destination address
        //00 = record type = data record
        //0C945C... = data - actual machine code but in ascii format
        //A4 = checksum = record validation
        
        
        hexRecordAddressCharactersAreHexadecimal = true;

        
        if (!((hexRecord[3] >= '0' && hexRecord[3] <= '9') || (hexRecord[3] >= 'A' && hexRecord[3] <= 'F') || (hexRecord[3] >= 'a' && hexRecord[3] <= 'f')))
        {
            hexRecordAddressCharactersAreHexadecimal = false;
        }


        if (!((hexRecord[4] >= '0' && hexRecord[4] <= '9') || (hexRecord[4] >= 'A' && hexRecord[4] <= 'F') || (hexRecord[4] >= 'a' && hexRecord[4] <= 'f')))
        {
            hexRecordAddressCharactersAreHexadecimal = false;
        }

        
        if (!((hexRecord[5] >= '0' && hexRecord[5] <= '9') || (hexRecord[5] >= 'A' && hexRecord[5] <= 'F') || (hexRecord[5] >= 'a' && hexRecord[5] <= 'f')))
        {
            hexRecordAddressCharactersAreHexadecimal = false;
        }


        if (!((hexRecord[6] >= '0' && hexRecord[6] <= '9') || (hexRecord[6] >= 'A' && hexRecord[6] <= 'F') || (hexRecord[6] >= 'a' && hexRecord[6] <= 'f')))
        {
            hexRecordAddressCharactersAreHexadecimal = false;
        }


        verifyingHexRecordAddressCharactersAreHexadecimalCompleted = true;
    }
    






    if (flashNewHexToEscWaitingForVerifyingHexRecordAddressCharactersAreHexadecimal == true && verifyingHexRecordAddressCharactersAreHexadecimalCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingHexRecordAddressCharactersAreHexadecimal = false;

        verifyingHexRecordAddressCharactersAreHexadecimalCompleted = false;


        if (hexRecordAddressCharactersAreHexadecimal == true)
        {
            convertHexRecordAddressFromAsciiToANumber = true;

            flashNewHexToEscWaitingForConvertingHexRecordAddressFromAsciiToANumber = true;
        }


        if (hexRecordAddressCharactersAreHexadecimal == false)
        {
            Serial.print(F("Hex Record Address Characters Were Not Valid Hexadecimal Characters\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));

            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();

            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }
    
    
    
    
    
    
    
    if (convertHexRecordAddressFromAsciiToANumber == true)
    {
        convertHexRecordAddressFromAsciiToANumber = false;
        
        
        hexRecordAddressWasSuccessfullyConverted = false;
    
        firstHexRecordAddressCharacterWasConverted = false;
        secondHexRecordAddressCharacterWasConverted = false;
        thirdHexRecordAddressCharacterWasConverted = false;
        fourthHexRecordAddressCharacterWasConverted = false;
    
    
        if (hexRecord[3] >= '0' && hexRecord[3] <= '9')
        {
            firstHexRecordAddressDigit = hexRecord[3] - '0';
            firstHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[3] >= 'A' && hexRecord[3] <= 'F')
        {
            firstHexRecordAddressDigit = hexRecord[3] - 'A' + 10;
            firstHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[3] >= 'a' && hexRecord[3] <= 'f')
        {
            firstHexRecordAddressDigit = hexRecord[3] - 'a' + 10;
            firstHexRecordAddressCharacterWasConverted = true;
        }
    
    
        if (hexRecord[4] >= '0' && hexRecord[4] <= '9')
        {
            secondHexRecordAddressDigit = hexRecord[4] - '0';
            secondHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[4] >= 'A' && hexRecord[4] <= 'F')
        {
            secondHexRecordAddressDigit = hexRecord[4] - 'A' + 10;
            secondHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[4] >= 'a' && hexRecord[4] <= 'f')
        {
            secondHexRecordAddressDigit = hexRecord[4] - 'a' + 10;
            secondHexRecordAddressCharacterWasConverted = true;
        }
    
    
        if (hexRecord[5] >= '0' && hexRecord[5] <= '9')
        {
            thirdHexRecordAddressDigit = hexRecord[5] - '0';
            thirdHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[5] >= 'A' && hexRecord[5] <= 'F')
        {
            thirdHexRecordAddressDigit = hexRecord[5] - 'A' + 10;
            thirdHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[5] >= 'a' && hexRecord[5] <= 'f')
        {
            thirdHexRecordAddressDigit = hexRecord[5] - 'a' + 10;
            thirdHexRecordAddressCharacterWasConverted = true;
        }
    
    
        if (hexRecord[6] >= '0' && hexRecord[6] <= '9')
        {
            fourthHexRecordAddressDigit = hexRecord[6] - '0';
            fourthHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[6] >= 'A' && hexRecord[6] <= 'F')
        {
            fourthHexRecordAddressDigit = hexRecord[6] - 'A' + 10;
            fourthHexRecordAddressCharacterWasConverted = true;
        }
    
        if (hexRecord[6] >= 'a' && hexRecord[6] <= 'f')
        {
            fourthHexRecordAddressDigit = hexRecord[6] - 'a' + 10;
            fourthHexRecordAddressCharacterWasConverted = true;
        }
    
    
        if (firstHexRecordAddressCharacterWasConverted == true && secondHexRecordAddressCharacterWasConverted == true && thirdHexRecordAddressCharacterWasConverted == true && fourthHexRecordAddressCharacterWasConverted == true)
        {
            hexRecordAddress = (firstHexRecordAddressDigit * 4096) + (secondHexRecordAddressDigit * 256) + (thirdHexRecordAddressDigit * 16) + fourthHexRecordAddressDigit;
    
            hexRecordAddressWasSuccessfullyConverted = true;
        }
    
        
        
        verifyingHexRecordAddressConversionCompleted = true;
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForConvertingHexRecordAddressFromAsciiToANumber == true && verifyingHexRecordAddressConversionCompleted == true)
    {
        flashNewHexToEscWaitingForConvertingHexRecordAddressFromAsciiToANumber = false;
    
        verifyingHexRecordAddressConversionCompleted = false;
    
    
        if (hexRecordAddressWasSuccessfullyConverted == true)
        {
            verifyHexRecordTypeCharactersAreHexadecimal = true;
    
            flashNewHexToEscWaitingForVerifyingHexRecordTypeCharactersAreHexadecimal = true;
        }
    
    
        if (hexRecordAddressWasSuccessfullyConverted == false)
        {
            Serial.print(F("Hex Record Address Could Not Be Converted Into A Number\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));
    
            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();
    
            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;
    
            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }
    






    if (verifyHexRecordTypeCharactersAreHexadecimal == true)
    {
        verifyHexRecordTypeCharactersAreHexadecimal = false;

        
        
        //:100000000C945C000C946E000C946E000C946E00A4
        //: = start
        //10 = byte count - 16 data bytes
        //0000 = Destination address
        //00 = record type = data record
        //0C945C... = data - actual machine code but in ascii format
        //A4 = checksum = record validation
        
        
        
        hexRecordTypeCharactersAreHexadecimal = false;

        firstHexRecordTypeCharacterIsHexadecimal = false;

        secondHexRecordTypeCharacterIsHexadecimal = false;


        if (hexRecord[7] >= '0' && hexRecord[7] <= '9')
        {
            firstHexRecordTypeCharacterIsHexadecimal = true;
        }

        if (hexRecord[7] >= 'A' && hexRecord[7] <= 'F')
        {
            firstHexRecordTypeCharacterIsHexadecimal = true;
        }

        if (hexRecord[7] >= 'a' && hexRecord[7] <= 'f')
        {
            firstHexRecordTypeCharacterIsHexadecimal = true;
        }


        if (hexRecord[8] >= '0' && hexRecord[8] <= '9')
        {
            secondHexRecordTypeCharacterIsHexadecimal = true;
        }

        if (hexRecord[8] >= 'A' && hexRecord[8] <= 'F')
        {
            secondHexRecordTypeCharacterIsHexadecimal = true;
        }

        if (hexRecord[8] >= 'a' && hexRecord[8] <= 'f')
        {
            secondHexRecordTypeCharacterIsHexadecimal = true;
        }


        if (firstHexRecordTypeCharacterIsHexadecimal == true && secondHexRecordTypeCharacterIsHexadecimal == true)
        {
            hexRecordTypeCharactersAreHexadecimal = true;
        }


        verifyingHexRecordTypeCharactersAreHexadecimalCompleted = true;
    }






     
    if (flashNewHexToEscWaitingForVerifyingHexRecordTypeCharactersAreHexadecimal == true && verifyingHexRecordTypeCharactersAreHexadecimalCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingHexRecordTypeCharactersAreHexadecimal = false;

        verifyingHexRecordTypeCharactersAreHexadecimalCompleted = false;


        if (hexRecordTypeCharactersAreHexadecimal == true)
        {
            determineIfHexRecordIsDataOrEndOfFile = true;

            flashNewHexToEscWaitingForDeterminingIfHexRecordIsDataOrEndOfFile = true;
        }


        if (hexRecordTypeCharactersAreHexadecimal == false)
        {
            Serial.print(F("Hex Record Type Characters Were Not Valid Hexadecimal Characters\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));

            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();

            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }






    
    if (determineIfHexRecordIsDataOrEndOfFile == true)
    {
        determineIfHexRecordIsDataOrEndOfFile = false;
    
        
        
        //:100000000C945C000C946E000C946E000C946E00A4
        //: = start
        //10 = byte count - 16 data bytes
        //0000 = Destination address
        //00 = record type = data record
        //0C945C... = data - actual machine code but in ascii format
        //A4 = checksum = record validation
        
        
        
        hexRecordIsDataRecord = false;
        hexRecordIsEndOfFileRecord = false;
        hexRecordTypeIsSupported = false;
    
    
        if (hexRecord[7] == '0' && hexRecord[8] == '0')
        {
            hexRecordIsDataRecord = true;
            hexRecordTypeIsSupported = true;
        }
    
    
        if (hexRecord[7] == '0' && hexRecord[8] == '1')
        {
            hexRecordIsEndOfFileRecord = true;
            hexRecordTypeIsSupported = true;
        }
    
    
        determiningIfHexRecordIsDataOrEndOfFileCompleted = true;
    }






    if (flashNewHexToEscWaitingForDeterminingIfHexRecordIsDataOrEndOfFile == true && determiningIfHexRecordIsDataOrEndOfFileCompleted == true)
    {
        flashNewHexToEscWaitingForDeterminingIfHexRecordIsDataOrEndOfFile = false;
    
        determiningIfHexRecordIsDataOrEndOfFileCompleted = false;
    
    
        
        if (hexRecordTypeIsSupported == true)
        {
            if (hexRecordIsDataRecord == true)
            {
                Serial.print(F("HEX record identified as a DATA record.\n"));
                
                
                verifyHexRecordDataCharactersAreHexadecimal = true;
        
                flashNewHexToEscWaitingForVerifyingHexRecordDataCharactersAreHexadecimal = true;
            }
        
        
            if (hexRecordIsEndOfFileRecord == true)
            {
                Serial.print(F("HEX record identified as the END OF FILE record.\n"));
                
                
                Serial.print(F("PACKET RECEIVED\n"));
                
                
                transmitEscBootloaderExitCommand = true;
                
                flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommand = true;
            }                         
        }
    
        if (hexRecordTypeIsSupported == false)
        {
            Serial.print(F("Hex Record Type Was Not A Valid Intel HEX Record Type\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));

            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();

            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }
    
    
    
    
    
    
    
    if (verifyHexRecordDataCharactersAreHexadecimal == true)
    {
        verifyHexRecordDataCharactersAreHexadecimal = false;


        hexRecordDataCharactersAreHexadecimal = true;

        countNum = 9;

        hexRecordDataCharacterEndingPosition = 9 + (hexRecordByteCount * 2);


        while (countNum < hexRecordDataCharacterEndingPosition)
        {
            currentHexRecordDataCharacterIsHexadecimal = false;


            if (hexRecord[countNum] >= '0' && hexRecord[countNum] <= '9')
            {
                currentHexRecordDataCharacterIsHexadecimal = true;
            }

            if (hexRecord[countNum] >= 'A' && hexRecord[countNum] <= 'F')
            {
                currentHexRecordDataCharacterIsHexadecimal = true;
            }

            if (hexRecord[countNum] >= 'a' && hexRecord[countNum] <= 'f')
            {
                currentHexRecordDataCharacterIsHexadecimal = true;
            }


            if (currentHexRecordDataCharacterIsHexadecimal == false)
            {
                hexRecordDataCharactersAreHexadecimal = false;
            }


            countNum = countNum + 1;
        }


        verifyingHexRecordDataCharactersAreHexadecimalCompleted = true;
    }







    if (flashNewHexToEscWaitingForVerifyingHexRecordDataCharactersAreHexadecimal == true && verifyingHexRecordDataCharactersAreHexadecimalCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingHexRecordDataCharactersAreHexadecimal = false;

        verifyingHexRecordDataCharactersAreHexadecimalCompleted = false;


        if (hexRecordDataCharactersAreHexadecimal == true)
        {
            convertHexRecordDataFromAsciiToBytes = true;

            flashNewHexToEscWaitingForConvertingHexRecordDataFromAsciiToBytes = true;
        }


        if (hexRecordDataCharactersAreHexadecimal == false)
        {
            Serial.print(F("Hex Record Data Characters Were Not Valid Hexadecimal Characters\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));

            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();

            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }







    if (convertHexRecordDataFromAsciiToBytes == true)
    {
        convertHexRecordDataFromAsciiToBytes = false;


        hexRecordDataWasSuccessfullyConverted = true;

        countNum = 9;
        hexRecordDataBytePosition = 0;


        while (countNum < hexRecordDataCharacterEndingPosition)
        {
            hexRecordDataFirstCharacterValue = 0;
            hexRecordDataSecondCharacterValue = 0;

            hexRecordDataFirstCharacterWasSuccessfullyConverted = false;
            hexRecordDataSecondCharacterWasSuccessfullyConverted = false;


            if (hexRecord[countNum] >= '0' && hexRecord[countNum] <= '9')
            {
                hexRecordDataFirstCharacterValue = hexRecord[countNum] - '0';

                hexRecordDataFirstCharacterWasSuccessfullyConverted = true;
            }

            if (hexRecord[countNum] >= 'A' && hexRecord[countNum] <= 'F')
            {
                hexRecordDataFirstCharacterValue = hexRecord[countNum] - 'A' + 10;

                hexRecordDataFirstCharacterWasSuccessfullyConverted = true;
            }

            if (hexRecord[countNum] >= 'a' && hexRecord[countNum] <= 'f')
            {
                hexRecordDataFirstCharacterValue = hexRecord[countNum] - 'a' + 10;

                hexRecordDataFirstCharacterWasSuccessfullyConverted = true;
            }


            if (hexRecord[countNum + 1] >= '0' && hexRecord[countNum + 1] <= '9')
            {
                hexRecordDataSecondCharacterValue = hexRecord[countNum + 1] - '0';

                hexRecordDataSecondCharacterWasSuccessfullyConverted = true;
            }

            if (hexRecord[countNum + 1] >= 'A' && hexRecord[countNum + 1] <= 'F')
            {
                hexRecordDataSecondCharacterValue = hexRecord[countNum + 1] - 'A' + 10;

                hexRecordDataSecondCharacterWasSuccessfullyConverted = true;
            }

            if (hexRecord[countNum + 1] >= 'a' && hexRecord[countNum + 1] <= 'f')
            {
                hexRecordDataSecondCharacterValue = hexRecord[countNum + 1] - 'a' + 10;

                hexRecordDataSecondCharacterWasSuccessfullyConverted = true;
            }


            if (hexRecordDataFirstCharacterWasSuccessfullyConverted == true && hexRecordDataSecondCharacterWasSuccessfullyConverted == true)
            {
                dataFromHexRecord[hexRecordDataBytePosition] = (hexRecordDataFirstCharacterValue * 16) + hexRecordDataSecondCharacterValue;
            }

            if (hexRecordDataFirstCharacterWasSuccessfullyConverted == false || hexRecordDataSecondCharacterWasSuccessfullyConverted == false)
            {
                hexRecordDataWasSuccessfullyConverted = false;
            }

            
            hexRecordDataBytePosition = hexRecordDataBytePosition + 1;
            
            countNum = countNum + 2;
        }


        verifyingHexRecordDataConversionCompleted = true;
    }







    if (flashNewHexToEscWaitingForConvertingHexRecordDataFromAsciiToBytes == true && verifyingHexRecordDataConversionCompleted == true)
    {
        flashNewHexToEscWaitingForConvertingHexRecordDataFromAsciiToBytes = false;

        verifyingHexRecordDataConversionCompleted = false;


        if (hexRecordDataWasSuccessfullyConverted == true)
        {
            Serial.print(F("HEX record successfully validated and converted into binary bytes.\n"));

            Serial.print(F("HEX record destination address: 0x"));
            Serial.println(hexRecordAddress, HEX);
            
            Serial.print(F("Number of data bytes in HEX record: "));
            Serial.println(hexRecordByteCount);
            
            
            sendEscBootloaderSetAddressCommand = true;

            flashNewHexToEscWaitingForSendingEscBootloaderSetAddressCommand = true;
        }


        if (hexRecordDataWasSuccessfullyConverted == false)
        {
            Serial.print(F("Hex Record Data Could Not Be Converted Into Binary Bytes\n"));
            Serial.print(F("Hex Record Was Therefore Corrupt - Closing Down\n"));
            Serial.print(F("Going Back To Spam Checking For Desktop App To Say - READY FOR HEX?\n"));

            Serial.print(F("Corrupt HEX Record: "));
            Serial.write(hexRecord, totalHexRecordSize);
            Serial.println();

            seeIfDesktopApplicationHasInitiatedReadyForHexCheckWithUs = true;

            flashNewHexToEscWaitingForSeeingIfDesktopAppHasInitiatedReadyForHexCheckWithUs = true;
        }
    }
    
    
    
    
    
    
    
    if (sendEscBootloaderSetAddressCommand == true)
    {
        sendEscBootloaderSetAddressCommand = false;
    
        
        Serial.print(F("sending ESC bootloader set address command\n"));
        
        
        crcMessage[0] = 0xFF;
        crcMessage[1] = 0x00;
        crcMessage[2] = highByte(hexRecordAddress);
        crcMessage[3] = lowByte(hexRecordAddress);
    
        crcMessageLength = 4;
    
    
        calculateCrcOfMessage = true;
    
        sendEscBootloaderSetAddressCommandWaitingForCalculatingCrcOfMessage = true;
    }







    if (sendEscBootloaderSetAddressCommandWaitingForCalculatingCrcOfMessage == true && calculatingCrcOfMessageCompleted == true)
    {
        sendEscBootloaderSetAddressCommandWaitingForCalculatingCrcOfMessage = false;
    
        calculatingCrcOfMessageCompleted = false;
    
    
        escSetAddressCommandTransmission[0] = crcMessage[0];
        escSetAddressCommandTransmission[1] = crcMessage[1];
        escSetAddressCommandTransmission[2] = crcMessage[2];
        escSetAddressCommandTransmission[3] = crcMessage[3];
    
        escSetAddressCommandTransmission[4] = lowByte(crcOfMessage);
        escSetAddressCommandTransmission[5] = highByte(crcOfMessage);
    
    
        transmitByteCount = 0;
    
        byteToTransmit = escSetAddressCommandTransmission[transmitByteCount];
    
    
        enterNestedBitbangTimingLoop = true;
    
        transmitAByteWithBitbangedUartFrame = true;
    
        flashNewHexToEscWaitingForTransmittingEscSetAddressCommandWithBitbangedUartFrame = true;
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForListeningForEscResponseForSetAddressCommand == true && listeningForEscResponseCompleted == true) 
    {
        flashNewHexToEscWaitingForListeningForEscResponseForSetAddressCommand = false;
        
        listeningForEscResponseCompleted = false;
        
        
        if (escBootloaderResponseFramesWereValid == true)
        {
            sendingEscBootloaderSetAddressCommandCompleted = true;                                         
        } 
        
        if (escBootloaderResponseFramesWereValid == false)
        {
            Serial.print(F("Retrying ESC firmware update since ESC failed to respond with success message...\n"));  
            Serial.print(F("in response to our set address command for our hex record ...\n"));      
        
        
            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;
            
            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;                                         
        }                                                                            
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForSendingEscBootloaderSetAddressCommand == true && sendingEscBootloaderSetAddressCommandCompleted == true)
    {
        flashNewHexToEscWaitingForSendingEscBootloaderSetAddressCommand = false;
    
        sendingEscBootloaderSetAddressCommandCompleted = false;
    
    
        
        
        verifyThatBootloaderResponseWasAValidResponse = true;
            
        flashNewHexToEscWaitingForVerifyingThatSetAddressCommandBootloaderResponseWasAValidResponse = true; 
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForVerifyingThatSetAddressCommandBootloaderResponseWasAValidResponse == true && verifyingEscResponseWasValidCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingThatSetAddressCommandBootloaderResponseWasAValidResponse = false;
        
        verifyingEscResponseWasValidCompleted = false;
        
        
        if (escBootloaderResponseMessageWasCorrect == true)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;
    
            
            Serial.print(F("ESC bootloader Set Address command acknowledged successfully.\n"));
            
            
            sendEscBootloaderSetBufferCommand = true;

            flashNewHexToEscWaitingForSendingEscBootloaderSetBufferCommand = true;
        }
    
    
        if (escBootloaderResponseMessageWasCorrect == false)
        {
            SREG = previousInterruptState;
    
    
            Serial.print(F("ESC bootloader response was not the expected response.\n"));
    
            Serial.print(F("Received response byte(s): "));
    
            countNum = 0;
    
            while (countNum < receivedEscResponseByteCount)
            {
                Serial.print(escBootloaderResponse[countNum], HEX);
                Serial.print(F(" "));
    
                countNum = countNum + 1;
            }
    
            Serial.println();
    
            
    
            Serial.print(F("Retrying ESC firmware update because ESC failed to respond correctly.\n"));
            
            
            
            
            
    
            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;
    
            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;
        }                                                                                                
    }
    
    
    
    
    
    
    
    if (sendEscBootloaderSetBufferCommand == true)
    {
        sendEscBootloaderSetBufferCommand = false;
        
        
        
        Serial.print(F("transmitting ESC bootloader Set Buffer command\n"));
        
        
        
        //format of the buffer command message
        //0	FE - send buffer command
        //1	00 - send buffer command part 2
        //2	Length of data in bytes - high byte
        //3	Length of data in bytes - low byte (03)
        //4	Header CRC low
        //5	Header CRC high
        //6	Data byte 1
        //7	Data byte 2
        //8	Data byte 3 - and so on... till all data is fed in
        //9	Data CRC low
        //10 Data CRC high
        
        
        crcMessage[0] = 0xFE;
        crcMessage[1] = 0x00;
        crcMessage[2] = highByte(hexRecordByteCount);
        crcMessage[3] = lowByte(hexRecordByteCount);
    
        crcMessageLength = 4;
    
    
        calculateCrcOfMessage = true;
    
        sendEscBootloaderSetBufferCommandWaitingForCalculatingHeaderCrcOfMessage = true;
    }






    
    if (sendEscBootloaderSetBufferCommandWaitingForCalculatingHeaderCrcOfMessage == true && calculatingCrcOfMessageCompleted == true)
    {
        sendEscBootloaderSetBufferCommandWaitingForCalculatingHeaderCrcOfMessage = false;
    
        calculatingCrcOfMessageCompleted = false;
    
        
        //format of the buffer command message
        //0	FE - send buffer command
        //1	00 - send buffer command part 2
        //2	Length of data in bytes - high byte
        //3	Length of data in bytes - low byte (03)
        //4	Header CRC low
        //5	Header CRC high
        //6	Data byte 1
        //7	Data byte 2
        //8	Data byte 3 - and so on... till all data is fed in
        //9	Data CRC low
        //10 Data CRC high
        
        
        escSetBufferCommandTransmission[0] = crcMessage[0];
        escSetBufferCommandTransmission[1] = crcMessage[1];
        escSetBufferCommandTransmission[2] = crcMessage[2];
        escSetBufferCommandTransmission[3] = crcMessage[3];
        
        escSetBufferCommandHeaderCrc = crcOfMessage;
    
    
        countNum = 0;
    
        while (countNum < hexRecordByteCount)
        {
            crcMessage[countNum] = dataFromHexRecord[countNum];
    
            countNum = countNum + 1;
        }
    
        crcMessageLength = hexRecordByteCount;
    
    
        calculateCrcOfMessage = true;
    
        sendEscBootloaderSetBufferCommandWaitingForCalculatingDataCrcOfMessage = true;
    }
    






    if (sendEscBootloaderSetBufferCommandWaitingForCalculatingDataCrcOfMessage == true && calculatingCrcOfMessageCompleted == true)
    {
        sendEscBootloaderSetBufferCommandWaitingForCalculatingDataCrcOfMessage = false;
    
        calculatingCrcOfMessageCompleted = false;
    
        
        
        //format of the buffer command message
        //0	FE - send buffer command
        //1	00 - send buffer command part 2
        //2	Length of data in bytes - high byte
        //3	Length of data in bytes - low byte (03)
        //4	Header CRC low
        //5	Header CRC high
        //6	Data byte 1
        //7	Data byte 2
        //8	Data byte 3 - and so on... till all data is fed in
        //9	Data CRC low
        //10 Data CRC high
        
        
        escSetBufferCommandDataCrc = crcOfMessage;
    
    
        escSetBufferCommandTransmission[4] = lowByte(escSetBufferCommandHeaderCrc);
        escSetBufferCommandTransmission[5] = highByte(escSetBufferCommandHeaderCrc);
    
    
        countNum = 0;
    
        escSetBufferDataBytePosition = 6;
    
        while (countNum < hexRecordByteCount)
        {
            escSetBufferCommandTransmission[escSetBufferDataBytePosition] = dataFromHexRecord[countNum];
    
            countNum = countNum + 1;
            escSetBufferDataBytePosition = escSetBufferDataBytePosition + 1;
        }
    
    
        escSetBufferDataCrcBytePosition = escSetBufferDataBytePosition;
    
        escSetBufferCommandTransmission[escSetBufferDataCrcBytePosition] = lowByte(escSetBufferCommandDataCrc);
    
        escSetBufferDataCrcBytePosition = escSetBufferDataCrcBytePosition + 1;
    
        escSetBufferCommandTransmission[escSetBufferDataCrcBytePosition] = highByte(escSetBufferCommandDataCrc);
    
    
        escSetBufferCommandTransmissionLength = hexRecordByteCount + 8;
    
    
        
    
    
        transmitByteCount = 0;
    
        byteToTransmit = escSetBufferCommandTransmission[transmitByteCount];
    
    
        enterNestedBitbangTimingLoop = true;
    
        transmitAByteWithBitbangedUartFrame = true;
    
        flashNewHexToEscWaitingForTransmittingEscSetBufferCommandWithBitbangedUartFrame = true;
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForListeningForEscResponseForSetBufferCommand == true && listeningForEscResponseCompleted == true)
    {
        flashNewHexToEscWaitingForListeningForEscResponseForSetBufferCommand = false;

        listeningForEscResponseCompleted = false;


        if (escBootloaderResponseFramesWereValid == true)
        {
            sendingEscBootloaderSetBufferCommandCompleted = true;
        }

        if (escBootloaderResponseFramesWereValid == false)
        {
            Serial.print(F("Retrying ESC firmware update since ESC failed to respond with success message...\n"));
            Serial.print(F("in response to our set buffer command for our hex record ...\n"));




            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;

            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;
        }
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForSendingEscBootloaderSetBufferCommand == true && sendingEscBootloaderSetBufferCommandCompleted == true)
    {
        flashNewHexToEscWaitingForSendingEscBootloaderSetBufferCommand = false;
    
        sendingEscBootloaderSetBufferCommandCompleted = false;
    
    
        
        verifyThatBootloaderResponseWasAValidResponse = true;

        flashNewHexToEscWaitingForVerifyingThatSetBufferCommandBootloaderResponseWasAValidResponse = true;
    }







    if (flashNewHexToEscWaitingForVerifyingThatSetBufferCommandBootloaderResponseWasAValidResponse == true && verifyingEscResponseWasValidCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingThatSetBufferCommandBootloaderResponseWasAValidResponse = false;

        verifyingEscResponseWasValidCompleted = false;


        if (escBootloaderResponseMessageWasCorrect == true)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;


            Serial.print(F("ESC bootloader Set Buffer command acknowledged successfully.\n"));

            
            sendEscBootloaderProgramFlashCommand = true;

            flashNewHexToEscWaitingForSendingEscBootloaderProgramFlashCommand = true;
        }


        if (escBootloaderResponseMessageWasCorrect == false)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;


            Serial.print(F("ESC bootloader response was not the expected response.\n"));
            Serial.print(F("- ie it did not accept our set buffer command.\n"));
            
            Serial.print(F("Received response byte(s): "));

            countNum = 0;

            while (countNum < receivedEscResponseByteCount)
            {
                Serial.print(escBootloaderResponse[countNum], HEX);
                Serial.print(F(" "));

                countNum = countNum + 1;
            }

            Serial.println();



            Serial.print(F("Retrying ESC firmware update because ESC failed to respond correctly.\n"));

            

            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;

            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;
        }
    }






    
    if (sendEscBootloaderProgramFlashCommand == true)
    {
        sendEscBootloaderProgramFlashCommand = false;


        Serial.print(F("transmitting ESC bootloader Program Flash command\n"));


        crcMessage[0] = 0x01;
        crcMessage[1] = 0x00;

        crcMessageLength = 2;


        calculateCrcOfMessage = true;

        sendEscBootloaderProgramFlashCommandWaitingForCalculatingCrcOfMessage = true;
    }
    






    if (sendEscBootloaderProgramFlashCommandWaitingForCalculatingCrcOfMessage == true && calculatingCrcOfMessageCompleted == true)
    {
        sendEscBootloaderProgramFlashCommandWaitingForCalculatingCrcOfMessage = false;

        calculatingCrcOfMessageCompleted = false;


        escProgramFlashCommandTransmission[0] = crcMessage[0];
        escProgramFlashCommandTransmission[1] = crcMessage[1];

        escProgramFlashCommandTransmission[2] = lowByte(crcOfMessage);
        escProgramFlashCommandTransmission[3] = highByte(crcOfMessage);


        transmitByteCount = 0;

        byteToTransmit = escProgramFlashCommandTransmission[transmitByteCount];


        enterNestedBitbangTimingLoop = true;

        transmitAByteWithBitbangedUartFrame = true;

        flashNewHexToEscWaitingForTransmittingEscProgramFlashCommandWithBitbangedUartFrame = true;
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForListeningForEscResponseForProgramFlashCommand == true && listeningForEscResponseCompleted == true)
    {
        flashNewHexToEscWaitingForListeningForEscResponseForProgramFlashCommand = false;

        listeningForEscResponseCompleted = false;


        if (escBootloaderResponseFramesWereValid == true)
        {
            sendingEscBootloaderProgramFlashCommandCompleted = true;
        }

        if (escBootloaderResponseFramesWereValid == false)
        {
            Serial.print(F("Retrying ESC firmware update since ESC failed to respond with success message...\n"));
            Serial.print(F("in response to our Program Flash command...\n"));


            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;

            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;
        }
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForSendingEscBootloaderProgramFlashCommand == true && sendingEscBootloaderProgramFlashCommandCompleted == true)
    {
        flashNewHexToEscWaitingForSendingEscBootloaderProgramFlashCommand = false;

        sendingEscBootloaderProgramFlashCommandCompleted = false;


        verifyThatBootloaderResponseWasAValidResponse = true;

        flashNewHexToEscWaitingForVerifyingThatProgramFlashCommandBootloaderResponseWasAValidResponse = true;
    }
    






    if (flashNewHexToEscWaitingForVerifyingThatProgramFlashCommandBootloaderResponseWasAValidResponse == true && verifyingEscResponseWasValidCompleted == true)
    {
        flashNewHexToEscWaitingForVerifyingThatProgramFlashCommandBootloaderResponseWasAValidResponse = false;

        verifyingEscResponseWasValidCompleted = false;


        if (escBootloaderResponseMessageWasCorrect == true)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;


            Serial.print(F("ESC bootloader Program Flash command acknowledged successfully.\n"));
            
            
            Serial.print(F("HEX RECORD SUCCESSFULLY PROGRAMMED INTO ESC.\n"));
            
            Serial.print(F("Moving on to the next HEX record...\n"));


            feedPacketIntoHexRecordArray = true;

            flashNewHexToEscWaitingForFeedingPacketIntoHexRecordArray = true;
        }


        if (escBootloaderResponseMessageWasCorrect == false)
        {
            // Restore the previous interrupt state.
            SREG = previousInterruptState;


            Serial.print(F("ESC bootloader response was not the expected response.\n"));
            Serial.print(F("- ie it did not successfully program our buffered data.\n"));

            Serial.print(F("Received response byte(s): "));

            countNum = 0;

            while (countNum < receivedEscResponseByteCount)
            {
                Serial.print(escBootloaderResponse[countNum], HEX);
                Serial.print(F(" "));

                countNum = countNum + 1;
            }

            Serial.println();



            Serial.print(F("Retrying ESC firmware update because ESC failed to respond correctly.\n"));


            attemptToRestartEscToEnterItsListeningSequenceStartupMode = true;

            flashNewHexToESCWaitingForAttemptToRestartESCToEnterItsListeningSequenceStartupMode = true;
        }
    }
    
    
    
    
    
    
    
    if (transmitEscBootloaderExitCommand == true)
    {
        transmitEscBootloaderExitCommand = false;
        
        
        Serial.print(F("sending ESC bootloader exit command.\n"));
        
        
        transmitByteCount = 0;

        byteToTransmit = escApplicationExitCommandTransmission[transmitByteCount];


        enterNestedBitbangTimingLoop = true;

        transmitAByteWithBitbangedUartFrame = true;

        flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommandWithBitbangedUartFrame = true;                                 
    }
    
    
    
    
    
    
    
    if (flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommand == true && transmittingEscBootloaderExitCommandCompleted == true)
    {
        flashNewHexToEscWaitingForTransmittingEscBootloaderExitCommand = false;
        
        transmittingEscBootloaderExitCommandCompleted = false;
        
        
        Serial.print(F("all hex records have been programmed over to ESC and the ESC has been\n")); 
        Serial.print(F("told to exit bootloader mode and just run the new firmware that has now\n")); 
        Serial.print(F("been inserted into its application space!\n"));    
        Serial.print(F("so flashing esc is DONE now...\n"));                                                      
    }
    
    
    
    
    
    
    
    
    
    
    
    
        
        
        
        
    
      
        
    
    
    
    
     
    
}





















