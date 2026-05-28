/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

/* 
 * StandardRTLSAnchorMain_TWR.ino
 * 
 * This is an example master anchor in a RTLS using two way ranging ISO/IEC 24730-62_2013 messages
 */

#include <DW1000Ng.hpp>
#include <DW1000NgUtils.hpp>
#include <DW1000NgRanging.hpp>
#include <DW1000NgRTLS.hpp>


// connection pins

const uint8_t PIN_SCK = 18;
const uint8_t PIN_MOSI = 23;
const uint8_t PIN_MISO = 19;
const uint8_t PIN_SS = 2;
const uint8_t PIN_RST = 15;
const uint8_t PIN_IRQ = 17;

// Extended Unique Identifier register. 64-bit device identifier. Register file: 0x01
char EUI[] = "AA:BB:CC:DD:EE:FF:00:01";   // 이 디바이스의 고유식별자 선언 /크기: 64바이트 / 콜론을 사용하여 8개의 16진수값으로 표현 

// 변수선언
double range_self;
double range_B;
double range_C;

boolean received_B = false;

byte target_eui[8]; //길이가 8인 byte형식의 배열 
byte tagA_shortAddress[] = {0x05, 0x00}; //{16진수로 05, 16진수로0}
byte tagB_shortAddress[] = {0x06, 0x00}; //{16}

byte anchor_b[] = {0x02, 0x00}; //앵커b주소 {2,0}
uint16_t next_anchor = 2;
byte anchor_c[] = {0x03, 0x00}; //앵커c주소 {3,0}

device_configuration_t DEFAULT_CONFIG = {   //모르겠음
    false,    //데이터 프레임 필터링
    true,     //수신 타임스탬프
    true,     //수신 시간 타임스탬프
    true,     //수신 신호 강도 타임스탬프
    false,    //데이터 프레임 필터링 통과 여부
    SFDMode::STANDARD_SFD,      // 표준 SFD(Synchronization Frame Delimiter) 모드를 사용
    Channel::CHANNEL_5,         // 5번 채널을 사용
    DataRate::RATE_6800KBPS,    // 데이터 전송 속도를 6800kbps로 설정
    PulseFrequency::FREQ_64MHZ, // 데이터 전송 속도를 6800kbps로 설정
    PreambleLength::LEN_128,    // 128비트 프리앰블 길이를 사용
    PreambleCode::CODE_12       //12번 프리앰블 코드를 사용합니다.
};

frame_filtering_configuration_t ANCHOR_FRAME_FILTER_CONFIG = { //모르겠음
    false,  //프레임 필터링에서 PAN ID 필터링
    false,  //프레임 필터링에서 데이터 프레임 필터링
    true,   //프레임 필터링에서 ACK 프레임 필터링
    false,  //프레임 필터링에서 MAC 프레임 필터링
    false,  //프레임 필터링에서 Beacon 프레임 필터링
    false,  //프레임 필터링에서 Control 프레임 필터링
    false,  //프레임 필터링에서 Unknown 프레임 필터링
    true    //프레임 필터링에서 Blink 프레임 필터링
};

void setup() {
    // DEBUG monitoring
    Serial.begin(115200);
    Serial.println(F("### DW1000Ng-arduino-ranging-anchorA ###"));
    // initialize the driver
    #if defined(ESP8266)
    DW1000Ng::initializeNoInterrupt(PIN_SS);
    #else
    DW1000Ng::initializeNoInterrupt(PIN_SS, PIN_RST);
    #endif
    Serial.println(F("DW1000Ng initialized ..."));
    // general configuration
    DW1000Ng::applyConfiguration(DEFAULT_CONFIG);
    DW1000Ng::enableFrameFiltering(ANCHOR_FRAME_FILTER_CONFIG);
    
    DW1000Ng::setEUI(EUI);

    DW1000Ng::setPreambleDetectionTimeout(64); //수신측 준비시간 (단위:ms)
    DW1000Ng::setSfdDetectionTimeout(273); //프레임의 시작과 끝 감지시간 (단위:ms)
    DW1000Ng::setReceiveFrameWaitTimeoutPeriod(5000); //일정 기간 동안 프레임을 수신하지 못할 경우 대기 동작을 종료하고 다음 동작을 수행하기 위한 설정 (단위:ms)

    DW1000Ng::setNetworkId(RTLS_APP_ID);
    DW1000Ng::setDeviceAddress(1);
	
    DW1000Ng::setAntennaDelay(16445);
    
    Serial.println(F("Committed configuration ..."));
    // DEBUG chip info and registers pretty printed
    char msg[128];
    DW1000Ng::getPrintableDeviceIdentifier(msg);
    Serial.print("Device ID: "); Serial.println(msg);
    DW1000Ng::getPrintableExtendedUniqueIdentifier(msg);
    Serial.print("Unique ID: "); Serial.println(msg);
    DW1000Ng::getPrintableNetworkIdAndShortAddress(msg);
    Serial.print("Network ID & Device Address: "); Serial.println(msg);
    DW1000Ng::getPrintableDeviceMode(msg);
    Serial.print("Device mode: "); Serial.println(msg);    
}

/* using https://math.stackexchange.com/questions/884807/find-x-location-using-3-known-x-y-location-using-trilateration */


void loop() {
    if(DW1000NgRTLS::receiveFrame()){   //프레임 수신 확인 DW1000NgRTLS 220번째 줄
    //receiveFrame : 태그에게 프레임 요청 
        size_t recv_len = DW1000Ng::getReceivedDataLength();  //len : 최종 계산된 길이 값 불러옴
        byte recv_data[recv_len];
        DW1000Ng::getReceivedData(recv_data, recv_len);

// tag메시지 :   // BLINK메시지 : 앵커가 태그에게 보내는 메시지
        if(recv_data[0] == BLINK) {  // DWRTLS파일의 59번째줄 0번째배열이 BLINK일 경우 해당루프 진입
        //// 블링크 메시지 수신 시
            if(recv_data[2] == 0) // DWRTLS파일의 59번째줄 2번째배열값이 '0'일 경우 해당루프 진입  
            {   //recv_data[2] : 송신자(앵커)의 주소
                DW1000NgRTLS::transmitRangingInitiation(&recv_data[2], tagA_shortAddress); //태그 A와의 거리 측정 초기화 68번째줄
                DW1000NgRTLS::waitForTransmission(); // DWG1000RTLS파일의 211번째줄 waitForTransmission함수 사용
                // 데이터 전송이 완료될 때까지 기다리고, 전송 상태를 초기화
                
                RangeAcceptResult result = DW1000NgRTLS::anchorRangeAccept(NextActivity::RANGING_CONFIRM, next_anchor);  // 거리 측정 결과
                //
                if(!result.success) return;
                range_self = result.range;

                String rangeString = "RangeA: "; rangeString += range_self; rangeString += " m";
                rangeString += "\t RX power: "; rangeString += DW1000Ng::getReceivePower(); rangeString += " dBm"; //Ng파일 2079줄 함수 호출 
                Serial.println(rangeString);
            }
            else if(recv_data[2] == 5)
            
            {   //태그 B와의 거리 측정 초기화
                DW1000NgRTLS::transmitRangingInitiation(&recv_data[2], tagB_shortAddress); //DW1000RTLS파일 68번쨰줄 함수 호출 후 
                DW1000NgRTLS::waitForTransmission();  // 데이터 전송이 완료될 때까지 기다리고, 전송 상태를 초기화

                RangeAcceptResult result = DW1000NgRTLS::anchorRangeAccept(NextActivity::RANGING_CONFIRM, next_anchor);
                if(!result.success) return; //result가 success가 아닐경우 이 loop탈출
                range_self = result.range;

                String rangeString = "RangeB: "; rangeString += range_self; rangeString += " m";
                rangeString += "\t RX power: "; rangeString += DW1000Ng::getReceivePower(); rangeString += " dBm";
                Serial.println(rangeString);
            }
        } else if(recv_data[9] == 0x60) {     //거리 값을 계산하여 출력  0x60: ??
            double range = static_cast<double>(DW1000NgUtils::bytesAsValue(&recv_data[10],2) / 1000.0); //9와10번째의 데이터를 2바이트로 변환 후 1000으로 나누어 'range'변수에 저장 (단위:m)
            String rangeReportString = "Range from: "; rangeReportString += recv_data[7]; 
            rangeReportString += " = "; rangeReportString += range;
            Serial.println(rangeReportString);
            if(received_B == false && recv_data[7] == anchor_b[0] && recv_data[8] == anchor_b[1]) { //received_B 변수가 false이고 recv_data[7] 값이 anchor_b 배열의 0번째 요소와 같고, recv_data[8] 값이 anchor_b 배열의 1번째 요소와 같다면,
                //anchor_b와 일치하면 태그 B와의 거리 값을 저장
                range_B = range;
                received_B = true;  //range_B 변수에 range 값을 저장하고, received_B 변수를 true로 설정
            } 
        }
    }

    
}