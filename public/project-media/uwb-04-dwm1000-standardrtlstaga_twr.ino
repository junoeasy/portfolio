/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

/* 
 * StandardRTLSTag_TWR.ino
 * 
 * This is an example tag in a RTLS using two way ranging ISO/IEC 24730-62_2013 messages
 */

#include <DW1000Ng.hpp>
#include <DW1000NgUtils.hpp>
#include <DW1000NgTime.hpp>
#include <DW1000NgConstants.hpp>
#include <DW1000NgRanging.hpp>
#include <DW1000NgRTLS.hpp>

// ROS Serial
#include <ros.h>
#include <ros/time.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Empty.h>
#include <std_msgs/Float32.h>
#include <sensor_msgs/JointState.h>
#include <geometry_msgs/Vector3.h>
#include <tf/tf.h>
#include <tf/transform_broadcaster.h>
#include <nav_msgs/Odometry.h>
#include <geometry_msgs/Point.h>
#include <geometry_msgs/PoseWithCovarianceStamped.h>
#include <geometry_msgs/PoseStamped.h>



ros::NodeHandle nh;
geometry_msgs::PoseWithCovarianceStamped tagA;
geometry_msgs::PoseStamped tagB;
ros::Publisher startPoint_pub("initialpose", &tagA);
ros::Publisher targetPoint_pub("move_base_simple/goal", &tagB);


// connection pins

const uint8_t PIN_SCK = 18;
const uint8_t PIN_MOSI = 23;
const uint8_t PIN_MISO = 19;
const uint8_t PIN_SS = 2;
const uint8_t PIN_RST = 15;
const uint8_t PIN_IRQ = 17;
double anchorrange[3];
// Extended Unique Identifier register. 64-bit device identifier. Register file: 0x01
char EUI[] = "AA:BB:CC:DD:EE:FF:00:00";

volatile uint32_t blink_rate = 200;

device_configuration_t DEFAULT_CONFIG = {
    false,
    true,
    true,
    true,
    false,
    SFDMode::STANDARD_SFD,
    Channel::CHANNEL_5,
    DataRate::RATE_6800KBPS,
    PulseFrequency::FREQ_64MHZ,
    PreambleLength::LEN_128,
    PreambleCode::CODE_12
};

frame_filtering_configuration_t TAG_FRAME_FILTER_CONFIG = {
    false,
    false,
    true,
    false,
    false,
    false,
    false,
    false
};

sleep_configuration_t SLEEP_CONFIG = {
    false,  // onWakeUpRunADC   reg 0x2C:00
    false,  // onWakeUpReceive
    false,  // onWakeUpLoadEUI
    true,   // onWakeUpLoadL64Param
    true,   // preserveSleep
    true,   // enableSLP    reg 0x2C:06
    false,  // enableWakePIN
    true    // enableWakeSPI
};

void setup() {
    // DEBUG monitoring
    Serial.begin(115200);
    Serial.println(F("### DW1000Ng-arduino-ranging-tagA ###"));

    // rosNode initialize
    nh.initNode();
    nh.advertise(startPoint_pub);
    nh.advertise(targetPoint_pub);


    // initialize the driver

    #if defined(ESP8266)
    DW1000Ng::initializeNoInterrupt(PIN_SS);
    #else
    DW1000Ng::initializeNoInterrupt(PIN_SS, PIN_RST);
    #endif
    Serial.println("DW1000Ng initialized ...");
    // general configuration
    DW1000Ng::applyConfiguration(DEFAULT_CONFIG);
    DW1000Ng::enableFrameFiltering(TAG_FRAME_FILTER_CONFIG);
    
    DW1000Ng::setEUI(EUI);

    DW1000Ng::setNetworkId(RTLS_APP_ID);

    DW1000Ng::setAntennaDelay(16445);

    DW1000Ng::applySleepConfiguration(SLEEP_CONFIG);

    DW1000Ng::setPreambleDetectionTimeout(15);
    DW1000Ng::setSfdDetectionTimeout(273);
    DW1000Ng::setReceiveFrameWaitTimeoutPeriod(2000);
    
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

void loop() {
    DW1000Ng::deepSleep();
    delay(blink_rate);      // 지정된 시간만큼 딜레이
    DW1000Ng::spiWakeup();   
    DW1000Ng::setEUI(EUI);
    
    RangeInfrastructureResult res = DW1000NgRTLS::tagTwrLocalize(1500);    //측정 요청을 보낸 앵커가 응답을 기다리는 최대 시간을 1500 마이크로초로 설정한 것
    //tagTwrLocalize 함수를 호출하여 태그의 위치를 추정 -> RangeInfrastructureResult 구조체 안에 success, new_blink_rate, 좌표 값 
    if(res.success){
        blink_rate = res.new_blink_rate;  //blink_rate 시간만큼 딜레이
        float x1, y1, x2, y2;  // 추정된 위치 값을 변수에 저장
        x1=res.x1;
        y1=res.y1;
        x2=res.x2;
        y2=res.y2;

        tagA.pose.pose.position.x=x1;     //taga(x1,y1)
        tagA.pose.pose.position.y=y1;
        tagA.pose.pose.orientation.w = 1.0;
        tagB.pose.position.x=x2;    //tagb(x2,y2)
        tagB.pose.position.y=y2;
        tagB.pose.orientation.w = 1.0 ;
        startPoint_pub.publish(&tagA);
        targetPoint_pub.publish(&tagB);
        //startPoint_pub과 targetPoint_pub 퍼블리셔를 통해 위치 메시지를 발행
        
        Serial.print("result  ");
        Serial.print(x1);
        Serial.print(", ");
        Serial.print(y1);
        Serial.print(", ");
        Serial.print(x2);
        Serial.print(", ");
        Serial.println(y2);
        
    }
    nh.spinOnce();
}