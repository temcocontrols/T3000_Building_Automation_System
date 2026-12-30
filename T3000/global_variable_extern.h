#pragma once

#include "Bacnet_Include.h"
#include "CM5\ud_str.h"
#include "global_define.h"
#include "Global_Struct.h"
#include "ProductModel.h"
#include <map>

#define MY_MBPOLL_REG_DIALOG_MSG (WM_USER + 557)
#define MY_MBPOLL_WRITE_REG_MSG (WM_USER + 558)

extern const int WRITE_ONE_SUCCESS_LIST;
extern const int WRITE_ONE_FAIL_LIST ;
extern const int WRITE_MULTI_SUCCESS_LIST  ;
extern const int WRITE_MULTI_FAIL_LIST  ;
extern HANDLE hwait_write_thread ;
extern bool no_mouse_keyboard_event_enable_refresh ;
extern CString USB_Serial;
extern int g_invoke_id;
extern vector <int> Change_Color_ID;
extern HANDLE hThread;
extern DWORD nThreadIDConnectPannel;
extern DWORD nThreadID;
extern DWORD nThreadID_mstp;
extern HWND hMbpollWnd;
extern HWND hMbpollWritePopWnd;
extern int regDetailsOpenedFrom;	// 0 = MbPoll.cpp; 1 = mbpollFunctions.cpp
extern int g_language;
extern const bool WRITE_SUCCESS;
extern const bool WRITE_FAIL ;
extern	   bool g_HumChamberThread;

extern			  BOOL g_bChamber;
extern bool list_mouse_click;
extern CString CurrentT3000Version;
extern BOOL g_SelectChanged;
//Fance_4
extern unsigned short product_register_value[20000];
extern unsigned short product_register_sensor_flag[5] ;
extern int product_type ;
extern int old_product_type;
extern HWND      m_building_config_hwnd;
extern bool g_fresh_T3000_background;
extern unsigned short multi_register_value_tcp[10000];
extern	unsigned short multi_register_value[4096];
extern unsigned short cm5_register_value[512]; //CM5
extern unsigned short m_buffer[512];//CM5
extern unsigned short reg_tstat6[1024];//tstat6_new
extern unsigned short reg_tststold[1024];
extern char charr[600][2][600];
extern unsigned short newtstat6[1024];


extern BOOL Flexflash;
extern BOOL FlexSP;
extern int FlexSPN;
extern int  MDAY,MNIGHT;
extern int MAWAY , MSLEEP ;

extern int nCom;
extern	CString program_path;
extern	volatile int g_tstat_id;
extern int g_protocol_support_ptp ;
extern int g_output_support_relinquish ;
//extern unsigned short output_relinquish_value[128];
extern  int g_mstp_deviceid; // Used for global access to MSTP based on Device id.
extern unsigned int g_serialNum;
extern	BOOL g_tstat_id_changed;
extern  BOOL g_bPauseMultiRead;     // for background read register
extern  int now_tstat_id;//for batch load/flash read/write
extern  CString selected_image_fordor; // Selected building directory
extern  CString g_strImagePathName;
extern	CString	g_strDatabasefilepath;
extern	CString g_strExePth;
extern  CString g_achive_folder;
extern  CString g_achive_folder_temp_txt;
extern  CString g_achive_folder_temp_db;
extern  CString g_achive_device_name_path;
extern  CString g_strImgeFolder;
extern  CString g_strBuildingFolder;
extern CString g_ext_database_path ; // Additional configuration database path
extern CString g_ext_mass_flash_path ; // Save multiple flash configuration file path for selected devices
extern  CString g_achive_monitor_datatbase_path ;
extern CString g_building_devicedatabase; // DeviceDatabase.mdb full path
extern BOOL g_mstp_flag;
extern	BOOL g_Scanfully;
extern	BOOL g_ScanSecurity;
extern	int g_nStartID;
extern	int g_nEndID;
extern BOOL g_bCancelScan;
extern int g_ScnnedNum;
extern CString g_strScanInfoPrompt;

extern int gCommunicationType;
extern CString g_strCurBuildingDatabasefilePath;
extern CString m_str_curBuilding_Domain_IP;
extern CString m_str_curBuilding_Domain_Port;
extern CString g_strTstat5a;
extern CString g_strTstat5b;
extern CString g_strTstat5b2;
extern CString g_strTstat5c;
extern CString g_strTstat5d;
extern CString g_strnetWork;
extern CString g_strTstat5f;
extern CString g_strTstat5g;
extern CString g_strTstat5e;
extern CString g_strTstat5h;
extern CString g_strTstat6;
extern CString g_strTstat7;
extern CString g_strOR485;
extern CString g_strPressure;
extern CString g_strLightingCtrl;
 extern CString g_strHumChamber;

extern int g_CommunicationType;
extern int m_nbaudrat;
extern CString showing_text;

extern  CCriticalSection  critical_section;
extern  CCriticalSection  register_critical_section;



extern BOOL g_buser_log_in;
extern BOOL g_bPrivilegeMannage;
extern CString g_strLoginUserName;
extern int g_UserLevel;

extern CString g_strSensorName;
extern CString g_strInName1;
extern CString g_strInName2;
extern CString g_strInName3;
extern CString g_strInName4;
extern CString g_strInName5;
extern CString g_strInName6;
extern CString g_strInName7;
extern CString g_strInName8;

extern CString g_strInHumName;		// for tstat6 humidity input
extern CString			   g_strInCO2;
extern CString g_strLightingSensor;

extern CString g_strOutName1;
extern CString g_strOutName2;
extern CString g_strOutName3;
extern CString g_strOutName4;
extern CString g_strOutName5;
extern CString g_strOutName6;
extern CString g_strOutName7;
extern CString g_strOutName8;
extern int g_ifanStatus;
extern CString g_strFan;

extern BOOL g_bEnableRefreshTreeView;

extern unsigned int g_llTxCount;
extern unsigned int g_llRxCount;
extern bool clear_status_bar ;
extern int g_llerrCount ;
extern BOOL g_unint;



extern int MODBUS_SERIALNUMBER_LOWORD                          ;

extern int MODBUS_SERIALNUMBER_HIWORD                          ;

extern int MODBUS_VERSION_NUMBER_LO                            ;
extern int MODBUS_VERSION_NUMBER_HI                            ;
extern int MODBUS_ADDRESS                                      ;
extern int MODBUS_PRODUCT_MODEL                                ;
extern int MODBUS_HARDWARE_REV                                 ;
extern int MODBUS_PIC_VERSION                                  ;
extern int MODBUS_HUM_PIC_VERSION                              ;
extern int MODBUS_ADDRESS_PLUG_N_PLAY                          ;

extern int MODBUS_CUSTOM_ADDRESS                               ;
extern int MODBUS_BASE_ADDRESS                                 ;
extern int MODBUS_UPDATE_STATUS                                ;
extern int MODBUS_UPDATE_PTR_HI                                ;
extern int MODBUS_UPDATE_PTR_LO                                ;
extern int MODBUS_SCRATCHPAD_ADDRESS                           ;
extern int MODBUS_HARDWARE_INFORMATION                         ;

extern int MODBUS_COOL_HEAT_MODE                               ;
extern int MODBUS_MODE_OPERATION                               ;
extern int MODBUS_SEQUENCE                                     ;
extern int MODBUS_DEGC_OR_F                                    ;
extern int MODBUS_FAN_MODE                                     ;
extern int MODBUS_POWERUP_MODE                                 ;
extern int MODBUS_AUTO_ONLY                                    ;
extern int MODBUS_FACTORY_DEFAULTS                             ;
extern int MODBUS_INFO_BYTE                                    ;
extern int MODBUS_BAUDRATE                                     ;
extern int MODBUS_OVERRIDE_TIMER                               ;
extern int MODBUS_OVERRIDE_TIMER_LEFT                          ;
extern int MODBUS_HEAT_COOL_CONFIG                             ;
extern int MODBUS_TIMER_ON                                     ;
extern int MODBUS_TIMER_OFF                                    ;
extern int MODBUS_TIMER_UNITS                                  ;
extern int MODBUS_DEAD_MASTER                                  ;
extern int MODBUS_SYSTEM_TIME_FORMAT                           ;
extern int MODBUS_FREE_COOL_CONFIG                             ;
extern int MODBUS_RS485_MODE                                   ;
extern int MODBUS_TEMPRATURE_CHIP                              ;
extern int MODBUS_ANALOG1_RANGE                                ;
extern int MODBUS_ANALOG2_RANGE                                ;
extern int MODBUS_ANALOG3_RANGE                                ;
extern int MODBUS_ANALOG4_RANGE                                ;
extern int MODBUS_ANALOG5_RANGE                                ;
extern int MODBUS_ANALOG6_RANGE                                ;
extern int MODBUS_ANALOG7_RANGE                                ;
extern int MODBUS_ANALOG8_RANGE                                ;
extern int MODBUS_INTERNAL_THERMISTOR                          ;
extern int MODBUS_ANALOG_INPUT1                                ;
extern int MODBUS_ANALOG_INPUT2                                ;
extern int MODBUS_ANALOG_INPUT3                                ;
extern int MODBUS_ANALOG_INPUT4                                ;
extern int MODBUS_ANALOG_INPUT5                                ;
extern int MODBUS_ANALOG_INPUT6                                ;
extern int MODBUS_ANALOG_INPUT7                                ;
extern int MODBUS_ANALOG_INPUT8                                ;
extern int MODBUS_EXTERNAL_SENSOR1                             ;
extern int MODBUS_EXTERNAL_SENSOR2                             ;
extern int MODBUS_INPUT_MANU_ENABLE                            ;
extern int MODBUS_FILTER                                       ;
extern int MODBUS_INPUT1_FILTER                                ;
extern int MODBUS_INPUT2_FILTER                                ;
extern int MODBUS_INPUT3_FILTER                                ;
extern int MODBUS_INPUT4_FILTER                                ;
extern int MODBUS_INPUT5_FILTER                                ;
extern int MODBUS_INPUT6_FILTER                                ;
extern int MODBUS_INPUT7_FILTER                                ;
extern int MODBUS_INPUT8_FILTER                                ;
extern int MODBUS_EX_SENSOR1_FILTER                            ;
extern int MODBUS_EX_SENSOR2_FILTER                            ;
extern int MODBUS_CALIBRATION_TERM                             ;
extern int MODBUS_CALIBRATION_INTERNAL_THERMISTOR              ;
extern int MODBUS_CALIBRATION_ANALOG1                          ;
extern int MODBUS_CALIBRATION_ANALOG2                          ;
extern int MODBUS_CALIBRATION_ANALOG3                          ;
extern int MODBUS_CALIBRATION_ANALOG4                          ;
extern int MODBUS_CALIBRATION_ANALOG5                          ;
extern int MODBUS_CALIBRATION_ANALOG6                          ;
extern int MODBUS_CALIBRATION_ANALOG7                          ;
extern int MODBUS_CALIBRATION_ANALOG8                          ;
extern int MODBUS_HUMCOUNT1_H                                  ;
extern int MODBUS_HUMRH1_H                                     ;
extern int MODBUS_HUMCOUNT2_H                                  ;
extern int MODBUS_HUMRH2_H                                     ;
extern int MODBUS_ANALOG1_FUNCTION                             ;
extern int MODBUS_ANALOG2_FUNCTION                             ;
extern int MODBUS_ANALOG3_FUNCTION                             ;
extern int MODBUS_ANALOG4_FUNCTION                             ;
extern int MODBUS_ANALOG5_FUNCTION                             ;
extern int MODBUS_ANALOG6_FUNCTION                             ;
extern int MODBUS_ANALOG7_FUNCTION                             ;
extern int MODBUS_ANALOG8_FUNCTION                             ;
extern int MODBUS_TABLE1_ZERO                                  ;
extern int MODBUS_TABLE1_HALFONE                               ;
extern int MODBUS_TABLE1_ONE                                   ;
extern int MODBUS_TABLE1_HALFTWO                               ;
extern int MODBUS_TABLE1_TWO                                   ;
extern int MODBUS_TABLE1_HALFTHREE                             ;
extern int MODBUS_TABLE1_THREE                                 ;
extern int MODBUS_TABLE1_HALFFOUR                              ;
extern int MODBUS_TABLE1_FOUR                                  ;
extern int MODBUS_TABLE1_HALFFIVE                              ;
extern int MODBUS_TABLE1_FIVE                                  ;
extern int MODBUS_TABLE2_ZERO                                  ;
extern int MODBUS_TABLE2_HALFONE                               ;
extern int MODBUS_TABLE2_ONE                                   ;
extern int MODBUS_TABLE2_HALFTWO                               ;
extern int MODBUS_TABLE2_TWO                                   ;
extern int MODBUS_TABLE2_HALFTHREE                             ;
extern int MODBUS_TABLE2_THREE                                 ;
extern int MODBUS_TABLE2_HALFFOUR                              ;
extern int MODBUS_TABLE2_FOUR                                  ;
extern int MODBUS_TABLE2_HALFFIVE                              ;
extern int MODBUS_TABLE2_FIVE                                  ;
extern int MODUBS_HUMIDITY_RH                                  ;
extern int MODBUS_HUMIDITY_FREQUENCY                           ;
extern int MODBUS_HUM_PIC_UPDATE                               ;
extern int MODBUS_HUM_CAL_NUM                                  ;
extern int MODBUS_HUM_CURRENT_DEFAULT                          ;
extern int MODBUS_MODE_OUTPUT1                                 ;
extern int MODBUS_MODE_OUTPUT2                                 ;
extern int MODBUS_MODE_OUTPUT3                                 ;
extern int MODBUS_MODE_OUTPUT4                                 ;
extern int MODBUS_MODE_OUTPUT5                                 ;
extern int MODBUS_OUTPUT1_SCALE                                ;
extern int MODBUS_OUTPUT2_SCALE                                ;
extern int MODBUS_DIGITAL_OUTPUT_STATUS                        ;
extern int MODBUS_COOLING_VALVE                                ;
extern int MODBUS_HEATING_VALVE                                ;
extern int MODBUS_DAC_OFFSET                                   ;
extern int MODBUS_OUTPUT1_DELAY_OFF_TO_ON                      ;
extern int MODBUS_OUTPUT2_DELAY_OFF_TO_ON                      ;
extern int MODBUS_OUTPUT3_DELAY_OFF_TO_ON                      ;
extern int MODBUS_OUTPUT4_DELAY_OFF_TO_ON                      ;
extern int MODBUS_OUTPUT5_DELAY_OFF_TO_ON                      ;
extern int MODBUS_OUTPUT6_DELAY_OFF_TO_ON                      ;
extern int MODBUS_OUTPUT7_DELAY_OFF_TO_ON                      ;
extern int MODBUS_DELAY1_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_DELAY2_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_DELAY3_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_DELAY4_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_DELAY5_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_DELAY6_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_DELAY7_OFF_TO_ON_TIME_CURRENT                ;
extern int MODBUS_OUTPUT1_DELAY_ON_TO_OFF                      ;
extern int MODBUS_OUTPUT2_DELAY_ON_TO_OFF                      ;
extern int MODBUS_OUTPUT3_DELAY_ON_TO_OFF                      ;
extern int MODBUS_OUTPUT4_DELAY_ON_TO_OFF                      ;
extern int MODBUS_OUTPUT5_DELAY_ON_TO_OFF                      ;
extern int MODBUS_OUTPUT6_DELAY_ON_TO_OFF                      ;
extern int MODBUS_OUTPUT7_DELAY_ON_TO_OFF                      ;
extern int MODBUS_DELAY1_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_DELAY2_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_DELAY3_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_DELAY4_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_DELAY5_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_DELAY6_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_DELAY7_ON_TO_OFF_TIME_CURRENT                ;
extern int MODBUS_CYCLING_DELAY                                ;
extern int MODBUS_CHANGOVER_DELAY                              ;
extern int MODBUS_VALVE_TRAVEL_TIME                            ;
extern int MODBUS_VALVE_PERCENT                                ;
extern int MODBUS_INTERLOCK_OUTPUT1                            ;
extern int MODBUS_INTERLOCK_OUTPUT2                            ;
extern int MODBUS_INTERLOCK_OUTPUT3                            ;
extern int MODBUS_INTERLOCK_OUTPUT4                            ;
extern int MODBUS_INTERLOCK_OUTPUT5                            ;
extern int MODBUS_INTERLOCK_OUTPUT6                            ;
extern int MODBUS_INTERLOCK_OUTPUT7                            ;
extern int MODBUS_FREEZE_DELAY_ON                              ;
extern int MODBUS_FREEZE_DELAY_OFF                             ;
extern int MODBUS_OUTPUT_MANU_ENABLE                           ;
extern int MODBUS_MANU_RELAY1                                  ;
extern int MODBUS_MANU_RELAY2                                  ;
extern int MODBUS_MANU_RELAY3                                  ;
extern int MODBUS_MANU_RELAY4                                  ;
extern int MODBUS_MANU_RELAY5                                  ;
extern int MODBUS_MANUAL_AO1                                   ;
extern int MODBUS_MANUAL_AO2                                   ;
extern int MODBUS_DEADMASTER_AUTO_MANUAL                       ;
extern int MODBUS_DEADMASTER_OUTPUT_STATE                      ;
extern int MODBUS_DEADMASTER_COOL_OUTPUT                       ;
extern int MODBUS_DEADMASTER_HEAT_OUTPUT                       ;
extern int MODBUS_OUTPUT1_FUNCTION                             ;
extern int MODBUS_OUTPUT2_FUNCTION                             ;
extern int MODBUS_OUTPUT3_FUNCTION                             ;
extern int MODBUS_OUTPUT4_FUNCTION                             ;
extern int MODBUS_OUTPUT5_FUNCTION                             ;
extern int MODBUS_OUTPUT6_FUNCTION                             ;
extern int MODBUS_OUTPUT7_FUNCTION                             ;
extern int MODBUS_FAN_SPEED                                    ;
extern int MODBUS_PID_OUTPUT1                                  ;
extern int MODBUS_PID_OUTPUT2                                  ;
extern int MODBUS_PID_OUTPUT3                                  ;
extern int MODBUS_PID_OUTPUT4                                  ;
extern int MODBUS_PID_OUTPUT5                                  ;
extern int MODBUS_PID_OUTPUT6                                  ;
extern int MODBUS_PID_OUTPUT7                                  ;
extern int MODBUS_UNIVERSAL_OUTPUT_BEGIN                       ;
extern int MODBUS_UNIVERSAL_OUTPUT_COOL1                       ;
extern int MODBUS_UNIVERSAL_OUTPUT_COOL2                       ;
extern int MODBUS_UNIVERSAL_OUTPUT_COOL3                       ;
extern int MODBUS_UNIVERSAL_OUTPUT_HEAT1                       ;
extern int MODBUS_UNIVERSAL_OUTPUT_HEAT2                       ;
extern int MODBUS_UNIVERSAL_OUTPUT_HEAT3                       ;
extern int MODBUS_FAN0_OPER_TABLE_COAST                        ;
extern int MODBUS_FAN0_OPER_TABLE_COOL1                        ;
extern int MODBUS_FAN0_OPER_TABLE_COOL2                        ;
extern int MODBUS_FAN0_OPER_TABLE_COOL3                        ;
extern int MODBUS_FAN0_OPER_TABLE_HEAT1                        ;
extern int MODBUS_FAN0_OPER_TABLE_HEAT2                        ;
extern int MODBUS_FAN0_OPER_TABLE_HEAT3                        ;
extern int MODBUS_FAN1_OPER_TABLE_COAST                        ;
extern int MODBUS_FAN1_OPER_TABLE_COOL1                        ;
extern int MODBUS_FAN1_OPER_TABLE_COOL2                        ;
extern int MODBUS_FAN1_OPER_TABLE_COOL3                        ;
extern int MODBUS_FAN1_OPER_TABLE_HEAT1                        ;
extern int MODBUS_FAN1_OPER_TABLE_HEAT2                        ;
extern int MODBUS_FAN1_OPER_TABLE_HEAT3                        ;
extern int MODBUS_FAN2_OPER_TABLE_COAST                        ;
extern int MODBUS_FAN2_OPER_TABLE_COOL1                        ;
extern int MODBUS_FAN2_OPER_TABLE_COOL2                        ;
extern int MODBUS_FAN2_OPER_TABLE_COOL3                        ;
extern int MODBUS_FAN2_OPER_TABLE_HEAT1                        ;
extern int MODBUS_FAN2_OPER_TABLE_HEAT2                        ;
extern int MODBUS_FAN2_OPER_TABLE_HEAT3                        ;
extern int MODBUS_FAN3_OPER_TABLE_COAST                        ;
extern int MODBUS_FAN3_OPER_TABLE_COOL1                        ;
extern int MODBUS_FAN3_OPER_TABLE_COOL2                        ;
extern int MODBUS_FAN3_OPER_TABLE_COOL3                        ;
extern int MODBUS_FAN3_OPER_TABLE_HEAT1                        ;
extern int MODBUS_FAN3_OPER_TABLE_HEAT2                        ;
extern int MODBUS_FAN3_OPER_TABLE_HEAT3                        ;
extern int MODBUS_FANAUT_OPER_TABLE_COAST                      ;
extern int MODBUS_FANAUT_OPER_TABLE_COOL1                      ;
extern int MODBUS_FANAUT_OPER_TABLE_COOL2                      ;
extern int MODBUS_FANAUT_OPER_TABLE_COOL3                      ;
extern int MODBUS_FANAUT_OPER_TABLE_HEAT1                      ;
extern int MODBUS_FANAUT_OPER_TABLE_HEAT2                      ;
extern int MODBUS_FANAUT_OPER_TABLE_HEAT3                      ;
extern int MODBUS_VALVE_OPERATION_TABLE_BEGIN                  ;
extern int MODBUS_VALVE_OPER_TABLE_COOL1                       ;
extern int MODBUS_VALVE_OPER_TABLE_COOL2                       ;
extern int MODBUS_VALVE_OPER_TABLE_COOL3                       ;
extern int MODBUS_VALVE_OPER_TABLE_HEAT1                       ;
extern int MODBUS_VALVE_OPER_TABLE_HEAT2                       ;
extern int MODBUS_VALVE_OPER_TABLE_HEAT3                       ;
extern int MODBUS_HEAT_UNIVERSAL_TABLE                         ;
extern int MODBUS_COOL_UNIVERSAL_TABLE                         ;
extern int MODBUS_HEAT_ORIGINAL_TABLE                          ;
extern int MODBUS_COOL_ORIGINAL_TABLE                          ;
extern int MODBUS_VALVE_OFF_TABLE_COAST                        ;
extern int MODBUS_VALVE_OFF_TABLE_COOL1                        ;
extern int MODBUS_VALVE_OFF_TABLE_COOL2                        ;
extern int MODBUS_VALVE_OFF_TABLE_COOL3                        ;
extern int MODBUS_VALVE_OFF_TABLE_HEAT1                        ;
extern int MODBUS_VALVE_OFF_TABLE_HEAT2                        ;
extern int MODBUS_VALVE_OFF_TABLE_HEAT3                        ;
extern int MODBUS_DEFAULT_SETPOINT                             ;
extern int MODBUS_SETPOINT_CONTROL                             ;
extern int MODBUS_DAYSETPOINT_OPTION                           ;
extern int MODBUS_MIDDLE_SETPOINT                              ;
extern int MODBUS_DAY_SETPOINT                                 ;
extern int MODBUS_DAY_COOLING_DEADBAND                         ;
extern int MODBUS_DAY_HEATING_DEADBAND                         ;
extern int MODBUS_DAY_COOLING_SETPOINT                         ;
extern int MODBUS_DAY_HEATING_SETPOINT                         ;
extern int MODBUS_NIGHT_SETPOINT                               ;
extern int MODBUS_APPLICATION                                  ;
extern int MODBUS_NIGHT_HEATING_DEADBAND                       ;
extern int MODBUS_NIGHT_COOLING_DEADBAND                       ;
extern int MODBUS_NIGHT_HEATING_SETPOINT                       ;
extern int MODBUS_NIGHT_COOLING_SETPOINT                       ;
extern int MODBUS_WINDOW_INTERLOCK_COOLING_SETPOINT         	 ;
extern int MODBUS_WINDOW_INTERLOCK_HEATING_SETPOINT            ;
extern int MODBUS_UNIVERSAL_NIGHTSET                           ;
extern int MODBUS_UNIVERSAL_SET                                ;
extern int MODBUS_UNIVERSAL_DB_HI                              ;
extern int MODBUS_UNIVERSAL_DB_LO                              ;
extern int MODBUS_ECOMONY_COOLING_SETPOINT                     ;
extern int MODBUS_ECOMONY_HEATING_SETPOINT                     ;
extern int MODBUS_POWERUP_SETPOINT                             ;
extern int MODBUS_MAX_SETPOINT                                 ;
extern int MODBUS_MIN_SETPOINT                                 ;
extern int MODBUS_MAX_SETPOINT2                                ;
extern int MODBUS_MIN_SETPOINT2                                ;
extern int MODBUS_MAX_SETPOINT3                                ;
extern int MODBUS_MIN_SETPOINT3                                ;
extern int MODBUS_MAX_SETPOINT4                                ;
extern int MODBUS_MIN_SETPOINT4                                ;
extern int MODBUS_SETPOINT_INCREASE                            ;
extern int MODBUS_FREEZE_TEMP_SETPOINT                         ;
extern int MODBUS_WALL_SETPOINT                                ;
extern int MODBUS_CEILING_SETPOINT                             ;
extern int MODBUS_AVERAGE_SETPOINT                             ;
extern int MODBUS_UNOCCUPIED_HEATING                           ;
extern int MODBUS_UNOCCUPIED_COOLING                           ;
extern int MODBUS_RH_SETPOINT                                  ;
extern int MODBUS_CURRENT1_SETPOINT                            ;
extern int MODBUS_TEMP_SELECT                                  ;
extern int MODBUS_INPUT1_SELECT                                ;
extern int MODBUS_COOLING_PID                                  ;
extern int MODBUS_COOLING_PTERM                                ;
extern int MODBUS_COOLING_ITERM                                ;
extern int MODBUS_UNIVERSAL_PTERM                              ;
extern int MODBUS_UNIVERSAL_ITERM                              ;
extern int MODBUS_PID_UNIVERSAL                                ;
extern int MODBUS_UNITS1_HIGH                                  ;
extern int MODBUS_UNITS1_LOW                                   ;
extern int MODBUS_UNITS2_HIGH                                  ;
extern int MODBUS_UNITS2_LOW                                   ;
extern int MODBUS_PID2_MODE_OPERATION                          ;
extern int MODBUS_KEYPAD_SELECT                                ;
extern int MODBUS_SPECIAL_MENU_LOCK                            ;
extern int MODBUS_DISPLAY                                      ;
extern int MODBUS_ICON                                         ;
extern int MODBUS_LAST_KEY_TIMER                               ;
extern int MODBUS_KEYPAD_VALUE                                 ;
extern int MODBUS_DISPLAY_HUNDRED                              ;
extern int MODBUS_DISPLAY_TEN                                  ;
extern int MODBUS_DISPLAY_DIGITAL                              ;
extern int MODBUS_DISPLAY_STATUS                               ;
extern int MODBUS_ROUND_DISPLAY                                ;
extern int MODBUS_MIN_ADDRESS                                  ;
extern int MODBUS_MAX_ADDRESS                                  ;
extern int MODBUS_EEPROM_SIZE                                  ;
extern int MODBUS_TIMER_SELECT                                 ;
extern int MODBUS_YEAR                                         ;
extern int MODBUS_MONTH                                        ;
extern int MODBUS_WEEK                                         ;
extern int MODBUS_DAY                                          ;
extern int MODBUS_HOUR                                         ;
extern int MODBUS_MINUTE                                       ;
extern int MODBUS_SECOND                                       ;
extern int MODBUS_DIAGNOSTIC_ALARM                             ;
extern int MODBUS_DAY1_EVENT1_HI                               ;
extern int MODBUS_DAY1_EVENT1_LO                               ;
extern int MODBUS_DAY1_EVENT2_HI                               ;
extern int MODBUS_DAY1_EVENT2_LO                               ;
extern int MODBUS_DAY1_EVENT3_HI                               ;
extern int MODBUS_DAY1_EVENT3_LO                               ;
extern int MODBUS_DAY1_EVENT4_HI                               ;
extern int MODBUS_DAY1_EVENT4_LO                               ;
extern int MODBUS_DAY2_EVENT1_HI                               ;
extern int MODBUS_DAY2_EVENT1_LO                               ;
extern int MODBUS_DAY2_EVENT2_HI                               ;
extern int MODBUS_DAY2_EVENT2_LO                               ;
extern int MODBUS_DAY2_EVENT3_HI                               ;
extern int MODBUS_DAY2_EVENT3_LO                               ;
extern int MODBUS_DAY2_EVENT4_HI                               ;
extern int MODBUS_DAY2_EVENT4_LO                               ;
extern int MODBUS_LCD_TURN_OFF                                 ;
extern int MODBUS_LINE1_CHAR1                                  ;
extern int MODBUS_LINE1_CHAR2                                  ;
extern int MODBUS_LINE1_CHAR3                                  ;
extern int MODBUS_LINE1_CHAR4                                  ;
extern int MODBUS_LINE2_CHAR1                                  ;
extern int MODBUS_LINE2_CHAR2                                  ;
extern int MODBUS_LINE2_CHAR3                                  ;
extern int MODBUS_LINE2_CHAR4                                  ;
extern int MODBUS_INTERNAL_CHAR1                               ;
extern int MODBUS_INTERNAL_CHAR2                               ;
extern int MODBUS_INTERNAL_CHAR3                               ;
extern int MODBUS_INTERNAL_CHAR4                               ;
extern int MODBUS_AI1_CHAR1                                    ;
extern int MODBUS_AI1_CHAR2                                    ;
extern int MODBUS_AI1_CHAR3                                    ;
extern int MODBUS_AI1_CHAR4                                    ;
extern int MODBUS_AI2_CHAR1                                    ;
extern int MODBUS_AI2_CHAR2                                    ;
extern int MODBUS_AI2_CHAR3                                    ;
extern int MODBUS_AI2_CHAR4                                    ;
extern int MODBUS_AI3_CHAR1                                    ;
extern int MODBUS_AI3_CHAR2                                    ;
extern int MODBUS_AI3_CHAR3                                    ;
extern int MODBUS_AI3_CHAR4                                    ;
extern int MODBUS_AI4_CHAR1                                    ;
extern int MODBUS_AI4_CHAR2                                    ;
extern int MODBUS_AI4_CHAR3                                    ;
extern int MODBUS_AI4_CHAR4                                    ;
extern int MODBUS_AI5_CHAR1                                    ;
extern int MODBUS_AI5_CHAR2                                    ;
extern int MODBUS_AI5_CHAR3                                    ;
extern int MODBUS_AI5_CHAR4                                    ;
extern int MODBUS_AI6_CHAR1                                    ;
extern int MODBUS_AI6_CHAR2                                    ;
extern int MODBUS_AI6_CHAR3                                    ;
extern int MODBUS_AI6_CHAR4                                    ;
extern int MODBUS_AI7_CHAR1                                    ;
extern int MODBUS_AI7_CHAR2                                    ;
extern int MODBUS_AI7_CHAR3                                    ;
extern int MODBUS_AI7_CHAR4                                    ;
extern int MODBUS_AI8_CHAR1                                    ;
extern int MODBUS_AI8_CHAR2                                    ;
extern int MODBUS_AI8_CHAR3                                    ;
extern int MODBUS_AI8_CHAR4                                    ;
extern int MODBUS_OUTPUT1_CHAR1                                ;
extern int MODBUS_OUTPUT1_CHAR2                                ;
extern int MODBUS_OUTPUT1_CHAR3                                ;
extern int MODBUS_OUTPUT1_CHAR4                                ;
extern int MODBUS_OUTPUT2_CHAR1                                ;
extern int MODBUS_OUTPUT2_CHAR2                                ;
extern int MODBUS_OUTPUT2_CHAR3                                ;
extern int MODBUS_OUTPUT2_CHAR4                                ;
extern int MODBUS_OUTPUT3_CHAR1                                ;
extern int MODBUS_OUTPUT3_CHAR2                                ;
extern int MODBUS_OUTPUT3_CHAR3                                ;
extern int MODBUS_OUTPUT3_CHAR4                                ;
extern int MODBUS_OUTPUT4_CHAR1                                ;
extern int MODBUS_OUTPUT4_CHAR2                                ;
extern int MODBUS_OUTPUT4_CHAR3                                ;
extern int MODBUS_OUTPUT4_CHAR4                                ;
extern int MODBUS_OUTPUT5_CHAR1                                ;
extern int MODBUS_OUTPUT5_CHAR2                                ;
extern int MODBUS_OUTPUT5_CHAR3                                ;
extern int MODBUS_OUTPUT5_CHAR4                                ;
extern int MODBUS_OUTPUT6_CHAR1                                ;
extern int MODBUS_OUTPUT6_CHAR2                                ;
extern int MODBUS_OUTPUT6_CHAR3                                ;
extern int MODBUS_OUTPUT6_CHAR4                                ;
extern int MODBUS_OUTPUT7_CHAR1                                ;
extern int MODBUS_OUTPUT7_CHAR2                                ;
extern int MODBUS_OUTPUT7_CHAR3                                ;
extern int MODBUS_OUTPUT7_CHAR4                                ;
extern int MODBUS_SCHEDULEA_CHAR1                              ;
extern int MODBUS_SCHEDULEA_CHAR2                              ;
extern int MODBUS_SCHEDULEA_CHAR3                              ;
extern int MODBUS_SCHEDULEA_CHAR4                              ;
extern int MODBUS_SCHEDULEB_CHAR1                              ;
extern int MODBUS_SCHEDULEB_CHAR2                              ;
extern int MODBUS_SCHEDULEB_CHAR3                              ;
extern int MODBUS_SCHEDULEB_CHAR4                              ;
extern int MODBUS_SCHEDULEC_CHAR1                              ;
extern int MODBUS_SCHEDULEC_CHAR2                              ;
extern int MODBUS_SCHEDULEC_CHAR3                              ;
extern int MODBUS_SCHEDULEC_CHAR4                              ;
extern int MODBUS_SCHEDULED_CHAR1                              ;
extern int MODBUS_SCHEDULED_CHAR2                              ;
extern int MODBUS_SCHEDULED_CHAR3                              ;
extern int MODBUS_SCHEDULED_CHAR4                              ;
extern int MODBUS_WALL_CHAR1                                   ;
extern int MODBUS_WALL_CHAR2                                   ;
extern int MODBUS_WALL_CHAR3                                   ;
extern int MODBUS_WALL_CHAR4                                   ;
extern int MODBUS_CEILING_CHAR1                                ;
extern int MODBUS_CEILING_CHAR2                                ;
extern int MODBUS_CEILING_CHAR3                                ;
extern int MODBUS_CEILING_CHAR4                                ;
extern int MODBUS_OUTDOOR_CHAR1                                ;
extern int MODBUS_OUTDOOR_CHAR2                                ;
extern int MODBUS_OUTDOOR_CHAR3                                ;
extern int MODBUS_OUTDOOR_CHAR4                                ;
extern int MODBUS_AVERAGE_CHAR1                                ;
extern int MODBUS_AVERAGE_CHAR2                                ;
extern int MODBUS_AVERAGE_CHAR3                                ;
extern int MODBUS_AVERAGE_CHAR4                                ;
extern int MODBUS_LCD_SCREEN1                                  ;
extern int MODBUS_LCD_SCREEN2                                  ;
extern int MODBUS_DEMAND_RESPONSE                              ;
extern int MODBUS_LOCK_REGISTER                                ;
extern int MODBUS_PIR_STAGE                                    ;
extern int MODBUS_FIRST_CAL_FLAG                               ;
extern int MODBUS_HUM_CAL_EREASE                               ;
extern int MODBUS_HUMCOUNT3_H                                  ;
extern int MODBUS_HUMRH3_H                                     ;
extern int MODBUS_HUMCOUNT4_H                                  ;
extern int MODBUS_HUMRH4_H                                     ;
extern int MODBUS_HUMCOUNT5_H                                  ;
extern int MODBUS_HUMRH5_H                                     ;
extern int MODBUS_HUMCOUNT6_H                                  ;
extern int MODBUS_HUMRH6_H                                     ;
extern int MODBUS_HUMCOUNT7_H                                  ;
extern int MODBUS_HUMRH7_H                                     ;
extern int MODBUS_HUMCOUNT8_H                                  ;
extern int MODBUS_HUMRH8_H                                     ;
extern int MODBUS_HUMCOUNT9_H                                  ;
extern int MODBUS_HUMRH9_H                                     ;
extern int MODBUS_HUMCOUNT10_H                                 ;
extern int MODBUS_HUMRH10_H                                    ;
extern int MODBUS_HUM_LOCK_A                                   ;
extern int MODBUS_HUM_LOCK_B                                   ;
extern int MODBUS_LCD_ROTATE_ENABLE                            ;
extern int MODBUS_SCHEDULE_ON_OFF                              ;
extern int MODBUS_DISP_ITEM_TEMPERATURE                        ;
extern int MODBUS_DISP_ITEM_SETPOINT                           ;
extern int MODBUS_DISP_ITEM_AI1                                ;
extern int MODBUS_DISP_ITEM_AI2                                ;
extern int MODBUS_DISP_ITEM_AI3                                ;
extern int MODBUS_DISP_ITEM_AI4                                ;
extern int MODBUS_DISP_ITEM_AI5                                ;
extern int MODBUS_DISP_ITEM_AI6                                ;
extern int MODBUS_DISP_ITEM_AI7                                ;
extern int MODBUS_DISP_ITEM_AI8                                ;
extern int MODBUS_DISP_ITEM_MODE                               ;
extern int MODBUS_DISP_ITEM_USER_INFO                          ;
extern int MODBUS_DISP_ITEM_CLOCK_DATE                         ;
extern int MODBUS_DISP_ITEM_CLOCK_TIME                         ;
extern int MODBUS_DISP_ITEM_EXTENAL_SENSOR1                    ;
extern int MODBUS_DISP_ITEM_EXTENAL_SENSOR2                    ;
extern int MODBUS_DISP_ITEM_EXTENAL_SENSOR3                    ;
extern int MODBUS_DISP_ITEM_EXTENAL_SENSOR4                    ;
extern int MODBUS_DISP_ITEM_OUT1                               ;
extern int MODBUS_DISP_ITEM_OUT2                               ;
extern int MODBUS_DISP_ITEM_OUT3                               ;
extern int MODBUS_DISP_ITEM_OUT4                               ;
extern int MODBUS_DISP_ITEM_OUT5                               ;
extern int MODBUS_DISP_ITEM_OUT6                               ;
extern int MODBUS_DISP_ITEM_OUT7                               ;
extern int MODBUS_OUTPUT_PWM_AUTO_COAST                        ;
extern int MODBUS_OUTPUT_PWM_AUTO_COOL1                        ;
extern int MODBUS_OUTPUT_PWM_AUTO_COOL2                        ;
extern int MODBUS_OUTPUT_PWM_AUTO_COOL3                        ;
extern int MODBUS_OUTPUT_PWM_AUTO_HEAT1                        ;
extern int MODBUS_OUTPUT_PWM_AUTO_HEAT2                        ;
extern int MODBUS_OUTPUT_PWM_AUTO_HEAT3                        ;
extern int MODBUS_PWM_OUT4                                     ;
extern int MODBUS_PWM_OUT5                                     ;
extern int MODBUS_SUN_ICON_CONTROL                             ;
extern int MODBUS_MOON_ICON_CONTROL                            ;
extern int MODBUS_EXT_SENSOR_TEMP_CAL                          ;
extern int MODBUS_BUTTON_LEFT1                                 ;
extern int MODBUS_BUTTON_LEFT2                                 ;
extern int MODBUS_BUTTON_LEFT3                                 ;
extern int MODBUS_BUTTON_LEFT4                                 ;


extern int MODBUS_HUM_HEATER_CONTROL_ENABLE;
extern int MODBUS_HUM_INPUT_MANUAL_ENABLE;
extern int MODBUS_HUM_INPUT_MANUAL_VALUE;
extern int MODBUS_CO2_INPUT_MANUAL_ENABLE;
extern int MODBUS_CO2_INPUT_VALUE    ;
extern int MODBUS_CO2_CALIBRATION_DATA   ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_BEGIN       ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_COOL1   ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_COOL2  ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_COOL3   ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_HEAT1  ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_HEAT2  ;
extern int MODBUS_UNIVERSAL_OFF_OUTPUT_HEAT3 ;
extern int MODBUS_UNIVERSAL_OFF_VALVE_BEGIN ;
extern int MODBUS_UNIVERSAL_OFF_VALVE_COOL1;
extern int MODBUS_UNIVERSAL_OFF_VALVE_COOL2 ;
extern int MODBUS_UNIVERSAL_OFF_VALVE_COOL3   ;
extern int MODBUS_UNIVERSAL_OFF_VALVE_HEAT1   ;
extern int MODBUS_UNIVERSAL_OFF_VALVE_HEAT2   ;
extern int MODBUS_UNIVERSAL_OFF_VALVE_HEAT3   ;

extern int MODBUS_VALUE_SENSOR        ;
extern int MODBUS_PIR_SELECT_ENABLE      ;
extern int MODBUS_PIR_REAL_VALUE    ;
extern int MODBUS_PIR_OCCUPIED      ;



extern int MODBUS_HEATING_PID                                  ;
extern int MODBUS_CALIBRATION                                  ;
extern int MODBUS_CALIBRATION_ANALOG_IN1                       ;
extern int MODBUS_DELAY                                        ;
extern int MODBUS_HEATING_PTERM                                ;
extern int MODBUS_HEATING_ITERM                                ;
extern int MODBUS_COOLING_DEADBAND                             ;
extern int MODBUS_HEATING_DEADBAND                             ;
extern int MODBUS_OUTPUT_SCALE                                 ;
extern int MODBUS_COOLING_SETPOINT                             ;
extern int MODBUS_HEATING_SETPOINT                             ;
extern int MODBUS_EXTERNAL_SENSOR_0                            ;
extern int MODBUS_EXTERNAL_SENSOR_1                            ;
extern int MODBUS_ANALOG_IN1                                   ;
extern int MODBUS_ANALOG_IN2                                   ;
extern int MODBUS_DIGITAL_IN1                                  ;
extern int MODBUS_LED1_CONTROL                                 ;
extern int MODBUS_LED2_CONTROL                                 ;
extern int MODBUS_LED3_CONTROL                                 ;
extern int MODBUS_LED4_CONTROL                                 ;
extern int MODBUS_LED5_CONTROL                                 ;
extern int MODBUS_LED6_CONTROL                                 ;
extern int MODBUS_LED7_CONTROL                                 ;
extern int MODBUS_INTERNAL_TEMP_IC                             ;
extern int MODBUS_CALIBRATION_ANALOG_IN2                       ;
extern int MODBUS_UNIVERSAL_VALVE_BEGIN                        ;
extern int MODBUS_UNIVERSAL_VALVE_COOL1                        ;
extern int MODBUS_UNIVERSAL_VALVE_COOL2                        ;
extern int MODBUS_UNIVERSAL_VALVE_COOL3                        ;
extern int MODBUS_UNIVERSAL_VALVE_HEAT1                        ;
extern int MODBUS_UNIVERSAL_VALVE_HEAT2                        ;
extern int MODBUS_UNIVERSAL_VALVE_HEAT3                        ;
extern int MODBUS_DIGITAL1_FUNCTION                            ;
extern int MODBUS_DIGITAL_INPUT                                ;
extern int MODBUS_DEBUGTIMER                                   ;
extern int MODBUS_FAN_GRIDPOINT                                ;
extern int MODBUS_MODE_GRIDPOINT                               ;
extern int MODBUS_HOLD_GRIDPOINT                               ;
extern int MODBUS_CONFIGURATION                                ;
extern int MODBUS_UTIL_MODE                                    ;
extern int MODBUS_ROTATION_OUT2                                ;
extern int MODBUS_ROTATION_OUT3                                ;
extern int MODBUS_ROTATION_OUT4                                ;
extern int MODBUS_ROTATION_OUT5                                ;
extern int MODBUS_ROTATION_TIME_LEFT                           ;
extern int MODBUS_FREE_COOL_OUT_TEMP                           ;
extern int MODBUS_NC_MASTER_TIME                               ;
extern int MODBUS_FREE_COOL_HYSTERISIS                         ;
extern int MODBUS_OUTPUT_FREE_COOL_COAST                       ;
extern int MODBUS_OUTPUT_FREE_COOL_COOL1                       ;
extern int MODBUS_OUTPUT_FREE_COOL_COOL2                       ;
extern int MODBUS_OUTPUT_FREE_COOL_COOL3                       ;
extern int MODBUS_OUTPUT_FREE_COOL_HEAT1                       ;
extern int MODBUS_OUTPUT_FREE_COOL_HEAT2                       ;
extern int MODBUS_OUTPUT_FREE_COOL_HEAT3                       ;
extern int MODBUS_MIN_AIR                                      ;
extern int MODBUS_OAT_HOTTEST                                  ;
extern int MODBUS_OAT_COLDEST                                  ;
extern int MODBUS_OFFSET_HOTTEST                               ;
extern int MODBUS_OFFSET_COLDEST                               ;
extern int MODBUS_TWO_BYTE_SETPOINT                            ;
extern int MODBUS_CURRENT_SETPOINT                             ;
extern int MODBUS_SETPOINT_OFFSET                              ;
extern int MODBUS_CHANGEOVER_SENSOR_MODE                       ;
extern int MODBUS_EXTERNAL_SENSOR_INUSE                        ;
extern int MODBUS_EXTERNAL_SENSOR_STATUS                       ;
extern int MODBUS_NEW_COOLING_SETPOINT                         ;
extern int MODBUS_LINE1_CHAR5                                  ;
extern int MODBUS_LINE1_CHAR6                                  ;
extern int MODBUS_LINE1_CHAR7                                  ;
extern int MODBUS_LINE1_CHAR8                                  ;
extern int MODBUS_WINDOW_INTERLOCK_DELAY                       ;
extern int MODBUS_LINE2_CHAR5                                  ;
extern int MODBUS_LINE2_CHAR6                                  ;
extern int MODBUS_LINE2_CHAR7                                  ;
extern int MODBUS_LINE2_CHAR8                                  ;
extern int MODBUS_DURA_WINTER_SUMMER                           ;
extern int MODBUS_FREE_COOL_SETPOINT                           ;
extern int MODBUS_FREE_COOL_MAX_SETPOINT                       ;
extern int MODBUS_FREE_COOL_MIN_SETPOINT                       ;
extern int MODBUS_FREE_COOL_MIN_DAMPER                         ;
extern int MODBUS_HEAT_COOL                                    ;
extern int MODBUS_TURN_OFF_FAN                                 ;
extern int MODBUS_UI_LINE1_CHAR1                               ;
extern int MODBUS_UI_LINE1_CHAR2                               ;
extern int MODBUS_UI_LINE1_CHAR3                               ;
extern int MODBUS_UI_LINE1_CHAR4                               ;
extern int MODBUS_UI_LINE2_CHAR1                               ;
extern int MODBUS_UI_LINE2_CHAR2                               ;
extern int MODBUS_UI_LINE2_CHAR3                               ;
extern int MODBUS_UI_LINE2_CHAR4                               ;
extern int MODBUS_UI_INTERNAL_CHAR1                            ;
extern int MODBUS_UI_INTERNAL_CHAR2                            ;
extern int MODBUS_UI_INTERNAL_CHAR3                            ;
extern int MODBUS_UI_INTERNAL_CHAR4                            ;
extern int MODBUS_UI_AI1_CHAR1                                 ;
extern int MODBUS_UI_AI1_CHAR2                                 ;
extern int MODBUS_UI_AI1_CHAR3                                 ;
extern int MODBUS_UI_AI1_CHAR4                                 ;
extern int MODBUS_UI_AI2_CHAR1                                 ;
extern int MODBUS_UI_AI2_CHAR2                                 ;
extern int MODBUS_UI_AI2_CHAR3                                 ;
extern int MODBUS_UI_AI2_CHAR4                                 ;
extern int MODBUS_UI_AI3_CHAR1                                 ;
extern int MODBUS_UI_AI3_CHAR2                                 ;
extern int MODBUS_UI_AI3_CHAR3                                 ;
extern int MODBUS_UI_AI3_CHAR4                                 ;
extern int MODBUS_UI_AI4_CHAR1                                 ;
extern int MODBUS_UI_AI4_CHAR2                                 ;
extern int MODBUS_UI_AI4_CHAR3                                 ;
extern int MODBUS_UI_AI4_CHAR4                                 ;
extern int MODBUS_UI_AI5_CHAR1                                 ;
extern int MODBUS_UI_AI5_CHAR2                                 ;
extern int MODBUS_UI_AI5_CHAR3                                 ;
extern int MODBUS_UI_AI5_CHAR4                                 ;
extern int MODBUS_UI_AI6_CHAR1                                 ;
extern int MODBUS_UI_AI6_CHAR2                                 ;
extern int MODBUS_UI_AI6_CHAR3                                 ;
extern int MODBUS_UI_AI6_CHAR4                                 ;
extern int MODBUS_UI_AI7_CHAR1                                 ;
extern int MODBUS_UI_AI7_CHAR2                                 ;
extern int MODBUS_UI_AI7_CHAR3                                 ;
extern int MODBUS_UI_AI7_CHAR4                                 ;
extern int MODBUS_UI_AI8_CHAR1                                 ;
extern int MODBUS_UI_AI8_CHAR2                                 ;
extern int MODBUS_UI_AI8_CHAR3                                 ;
extern int MODBUS_UI_AI8_CHAR4                                 ;
extern int MODBUS_WINDOW_HEATING_SETPOINT                      ;
extern int MODBUS_WINDOW_COOLING_SETPOINT                      ;
extern int MODBUS_RELAY_PWM_ENABLE                             ;
extern int MODBUS_RELAY_PWM_TOTAL_DUTY                         ;
extern int MODBUS_RELAY_PWM_HIGH_DUTY                          ;

extern	int	MODBUS_SUPPLY_SETPOINT	;
extern	int	MODBUS_MAX_SUPPLY_SETPOINT	;
extern	int	MODBUS_MIN_SUPPLY_SETPOINT	;
extern	int	MODBUS_MAX_AIRFLOW_COOLING	;
extern	int	MODBUS_MAX_AIRFLOW_HEATING	;
extern	int	MODBUS_MIN_AIRFLOW	;
extern	int	MODBUS_AIRFLOW_SETPOINT 	;
extern	int	MODBUS_VAV_CONTROL	;
extern	int	MODBUS_SUPPLY_TEMP_SELECT	;
extern	int	MODBUS_PID3_VALVE_OPERATION_TABLE_BEGIN 	;
extern	int	MODBUS_PID3_VALVE_OPER_TABLE_COOL1	;
extern	int	MODBUS_PID3_VALVE_OPER_TABLE_COOL2	;
extern	int	MODBUS_PID3_VALVE_OPER_TABLE_COOL3	;
extern	int	MODBUS_PID3_VALVE_OPER_TABLE_HEAT1	;
extern	int	MODBUS_PID3_VALVE_OPER_TABLE_HEAT2	;
extern	int	MODBUS_PID3_VALVE_OPER_TABLE_HEAT3	;
extern	int	MODBUS_PID3_COOLING_DB	;
extern	int	MODBUS_PID3_HEATING_DB	;
extern	int	MODBUS_PID3_PTERM	;
extern	int	MODBUS_PID3_ITERM	;
extern	int	MODBUS_PID3_HEAT_STAGE	;
extern	int	MODBUS_PID3_COOL_STAGE	;
extern	int	MODBUS_PID3_OUTPUT	;
extern	int	MODBUS_PID3_OUTPUT_BEGIN	;
extern	int	MODBUS_PID3_OUTPUT_COOL1	;
extern	int	MODBUS_PID3_OUTPUT_COOL2	;
extern	int	MODBUS_PID3_OUTPUT_COOL3	;
extern	int	MODBUS_PID3_OUTPUT_HEAT1	;
extern	int	MODBUS_PID3_OUTPUT_HEAT2	;
extern	int	MODBUS_PID3_OUTPUT_HEAT3	;
//extern	int	MODBUS_OUTPUT6_FUNCTION		;
//extern	int	MODBUS_OUTPUT7_FUNCTION		;
//extern	int	MODBUS_ANALOG3_FUNCTION		;
//extern	int	MODBUS_ANALOG4_FUNCTION		;
//extern	int	MODBUS_ANALOG5_FUNCTION		;
//extern	int	MODBUS_ANALOG6_FUNCTION		;
//extern	int	MODBUS_ANALOG7_FUNCTION		;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_BEGIN  ;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_COOL1  ;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_COOL2  ;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_COOL3  ;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_HEAT1  ;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_HEAT2  ;
extern	int	MODBUS_PID3_VALVE_OFF_TABLE_HEAT3  ;
extern	int	MODBUS_PID3_OFF_OUTPUT_BEGIN	   ;
extern	int	MODBUS_PID3_OFF_OUTPUT_COOL1	   ;
extern	int	MODBUS_PID3_OFF_OUTPUT_COOL2	   ;
extern	int	MODBUS_PID3_OFF_OUTPUT_COOL3	   ;
extern	int	MODBUS_PID3_OFF_OUTPUT_HEAT1	   ;
extern	int	MODBUS_PID3_OFF_OUTPUT_HEAT2	   ;
extern	int	MODBUS_PID3_OFF_OUTPUT_HEAT3	   ;
extern int MODBUS_HEAT_COOL_MODE ;
extern int MODBUS_PID3_DAY_SETPOINT;
extern int MODBUS_PID3_NIGHT_SETPOINT;
extern int MODBUS_PID_D_TERM ;
extern int MODBUS_PID_SAMPLE_TIME ;

extern int selected_product_index;
extern HTREEITEM selected_tree_item;
#pragma region For_bacnet

extern CString cus_digital_off[BAC_CUSTOMER_UNITS_COUNT];		// Used to save customer-defined units
extern CString cus_digital_on[BAC_CUSTOMER_UNITS_COUNT];
//Custom forward logic or reverse logic;
// extern int     cus_direction[BAC_CUSTOMER_UNITS_COUNT]; // Custom direction: forward logic or reverse logic.
extern CString temp_unit[BAC_CUSTOMER_UNITS_COUNT];
extern CString Custom_Digital_Range[BAC_CUSTOMER_UNITS_COUNT];
//If this device hasn't read customer unit item, need to try to read it, older versions don't have it;
extern bool read_customer_unit;	// If this device has never read the customer-unit item, try to read it. Older firmware did not have it.
//When reply received, flag is set to true;
extern bool receive_custom_unit; // Set the flag true when a reply is received.
extern bool read_analog_customer_unit;  // This is the simulated customer table.
extern bool read_msv_table; //MSV table
extern CString Custom_Msv_Range[BAC_MSV_COUNT + 1];// Stores a customer multi-state, for example the display AAA/BBB/CCC.
extern CString Analog_Custom_Units[BAC_ALALOG_CUSTMER_RANGE_TABLE_COUNT];
extern CString Analog_Variable_Units[BAC_VARIABLE_CUS_UNIT_COUNT];
extern unsigned char bacnet_add_id[254];
extern int bacnet_device_type;
extern int g_bac_instance;
extern unsigned int g_sub_instace;
extern unsigned int g_selected_serialnumber;
extern unsigned char refresh_input;
extern unsigned char refresh_output;

extern unsigned int g_selected_product_id;
extern unsigned short g_mac;
extern HWND MainFram_hwd;
extern HWND BacNet_hwd;//Used for send a message to father delete the dlg;
extern int bac_ranges_type;
extern int bac_range_number_choose;

extern int bac_program_pool_size;
extern int bac_program_size;
extern int bac_free_memory;
extern int bac_read_which_list;
extern bool bac_read_all_results;
extern bool bac_input_read_results;
extern bool bac_output_read_results;
extern bool bac_variable_read_results;
extern bool bac_program_read_results;
extern bool bac_weekly_read_results;
extern bool bac_annual_read_results;
extern bool bac_time_command_read_results;
extern bool bac_controller_read_results;
extern bool bac_screen_read_results;
extern bool bac_monitor_read_results;
extern bool bac_programcode_read_results;
extern bool bac_weeklycode_read_results;
extern bool bac_annualcode_read_results;
extern bool bac_alarmlog_read_results;
extern bool bac_tstat_read_results;
extern bool bac_basic_setting_read_results;
extern bool bac_customer_unit_read_results;
extern bool bac_user_login_read_results;
extern bool bac_graphic_label_read_results;
extern bool bac_remote_point_read_results;
extern bool bac_cm5_graphic;

extern unsigned char  bac_gloab_panel;
extern unsigned char g_thread_max_mac_id ; // MSTP MAC ID the customer last clicked.
extern int input_list_line;
extern int output_list_line;
extern int program_list_line ;
extern int weekly_list_line ;
extern int annual_list_line ;
extern int screen_list_line ;
extern int monitor_list_line;
extern int analog_range_tbl_line;
extern int msv_range_tbl_line;
extern Time_block_mini Device_time;
extern int ext_io_list_line;

extern HWND      g_hwnd_now;
extern HWND      m_input_dlg_hwnd;
extern HWND      m_output_dlg_hwnd;
extern HWND      m_pragram_dlg_hwnd;
extern HWND      m_program_edit_hwnd;
extern HWND      m_variable_dlg_hwnd;
extern HWND      m_pvar_dlg_hwnd;
extern HWND      m_array_dlg_hwnd;
extern HWND      m_weekly_dlg_hwnd;
extern HWND      m_annual_dlg_hwnd;
extern HWND      m_schedule_time_dlg_hwnd;
extern HWND      m_schedule_day_dlg_hwnd;
extern HWND      m_controller_dlg_hwnd;
extern HWND      m_screen_dlg_hwnd;
extern HWND		 m_screenedit_dlg_hwnd;
extern HWND	     m_monitor_dlg_hwnd;
extern HWND	     m_alarmlog_dlg_hwnd;
extern HWND      m_alarmwindow_dlg_hwnd;
extern HWND      m_tstat_dlg_hwnd;
extern HWND      m_setting_dlg_hwnd;
extern HWND      m_flash_multy_hwnd;
extern HWND      m_custom_digital_range_dlg_hwnd;
extern HWND      m_scan_dlg_hwnd;
extern HWND	     m_tcp_server_hwnd;
extern HWND      m_user_login_hwnd;
extern HWND      m_user_config_hwnd;
extern HWND      m_add_label;
extern HWND      m_edit_label;
extern HWND      m_at_command_hwnd;
extern HWND      m_remote_point_hwnd;
extern HWND		 m_program_debug_list_hwnd;
extern HWND		 m_statusbar_hwnd ;
extern HWND	     m_ext_io_dlg_hwmd ;
extern HWND		 analog_cus_range_dlg;
extern HWND      m_tstat_schedule_dlg_hwnd ;
extern HWND      m_t3000_log_window ;
extern HWND      m_msv_dlg_hwnd;
extern Str_Setting_Info g_Device_Basic_Setting[256];
extern Str_MISC g_Device_Misc_Data[256] ;
extern vector < vector<Str_out_point> >			        g_Output_data; // Collection of outputs for every panel.
extern vector < vector<Str_in_point> >				    g_Input_data; // Collection of inputs for every panel.
extern vector < vector<Str_program_point> >		        g_Program_data;
extern vector < vector<Str_variable_point> >		    g_Variable_data;
extern vector < vector<Str_variable_point> >		    g_pvar_data;
extern vector < vector<Str_weekly_routine_point> >      g_Weekly_data;
extern vector < vector<Str_annual_routine_point> >      g_Annual_data;
extern vector < vector<Str_schedual_time_point> >       g_Schedual_Time_data;
extern vector < vector<Str_schedual_time_flag> >        g_Schedual_time_flag;
extern vector < vector<Str_controller_point> >          g_controller_data;
extern vector < vector<Control_group_point> >           g_screen_data;
extern vector < vector<Str_tstat_schedule> >            g_tatat_schedule_data;
extern vector < vector<Str_monitor_point> >             g_monitor_data;
extern vector < vector<Str_TstatInfo_point> >           g_Tstat_data;
extern vector < vector<Str_userlogin_point> >           g_user_login_data;
extern vector < vector<Alarm_point> >				    g_alarmlog_data;
extern vector < vector<Str_label_point> >			    g_graphic_label_data;// Label information inside a picture is stored on the device.
extern vector < vector<Str_Units_element> >		        g_customer_unit_data;
extern vector < vector<Str_table_point> >		        g_analog_custmer_range;
extern vector < vector<Str_variable_uint_point> >       g_variable_analog_unite;
extern vector < vector<Str_Extio_point> >			    g_extio_config_data;
extern vector < vector<Str_MSV> >					    g_msv_data;
extern byte	gp_DayState[256][8][ANNUAL_CODE_SIZE];
extern byte	g_DayState[8][ANNUAL_CODE_SIZE];


extern Str_in_point s_Input_data[256];
extern Str_out_point s_Output_data[256];
extern Str_variable_point s_Variable_data[256];
extern Str_variable_point s_pvar_data[128];
extern Str_controller_point s_controller_data[16];
extern Str_program_point  s_Program_data[16];
extern Str_array_point s_Array_data;
extern Str_weekly_routine_point s_Weekly_data[8];
extern Str_annual_routine_point s_Annual_data[4];
extern Control_group_point s_screen_data[16];
extern Str_monitor_point s_monitor_data[12];
extern Str_t3_screen_Json s_json_screen_data;
extern str_webview_logging_time g_logging_time[256];
extern Str_item_Json s_json_item_data[BAC_GRPHIC_JSON_ITEM_COUNT]; // Global cache of JSON item values from other panels.
extern vector <_panel_info> g_bacnet_panel_info; // Container that maps an object instance to a panel number.
extern vector <Str_out_point> m_Output_data;
extern vector <Str_in_point>  m_Input_data;
extern vector <Str_program_point>  m_Program_data;
extern vector <Str_array_point> m_Array_data;
extern vector < vector<Str_array_point> > g_array_data;
extern vector <Str_variable_point>  m_Variable_data;
extern vector <Str_variable_point>  m_pvar_data;
extern vector <Str_weekly_routine_point> m_Weekly_data;
extern vector <Str_annual_routine_point> m_Annual_data;
extern vector <Str_schedual_time_point> m_Schedual_Time_data;
extern vector <Str_schedual_time_flag> m_Schedual_time_flag;
extern vector <Str_controller_point> m_controller_data;
extern vector <Control_group_point> m_screen_data;
extern vector <Str_tstat_schedule> m_tatat_schedule_data;
extern vector <Str_monitor_point> m_monitor_data;
extern vector <_Bac_Scan_Com_Info> m_bac_handle_Iam_data;
extern vector <_Graphic_Value_Info> m_graphic_refresh_data;
extern vector <bacnet_standard_Info> m_standard_graphic_refresh_data;
extern vector <_Bac_Scan_results_Info> m_bac_scan_result_data;
extern vector <Alarm_point> m_alarmlog_data;
extern bacnet_panel_object_info g_bac_panel[256]; // Used to look up a panel from an object instance.
extern vector <refresh_net_device> m_refresh_net_device_data;
extern vector <refresh_subnet_device> m_refresh_subnet_status;
extern vector <refresh_net_device> m_T3BB_device_data;
extern vector <Str_TstatInfo_point> m_Tstat_data;
extern Str_Remote_TstDB m_remote_device_db;
extern vector <Str_Units_element> m_custom_unit_data;
extern vector <Str_userlogin_point> m_user_login_data;
extern vector <Str_table_point> m_analog_custmer_range;
extern vector <Str_variable_uint_point> m_variable_analog_unite;
extern vector <Str_Extio_point> m_extio_config_data;
extern vector <Str_MSV> m_msv_data;
extern vector <int>  m_Input_data_instance;
extern vector <int>  m_Output_data_instance;
extern vector <int>  m_Variable_data_instance;
extern vector <int>  m_Weekly_data_instance;
extern vector <int>  m_Annual_data_instance;
extern vector <GSM_connection_info> m_gsm_connect_info;
extern vector <Scan_Info> m_scan_info;
extern vector <Scan_Info> m_scan_info_buffer;
extern vector <Client_Info> m_tcp_connect_info;
extern vector <Str_label_point> m_graphic_label_data;	// Label information inside a picture is stored on the device.
extern vector <Str_t3_screen_Json> m_json_screen_data;		extern	vector < vector<Str_t3_screen_Json> >		  g_json_screen_data;// Screen information is stored on the device.
extern vector <Str_item_Json> m_json_item_data;			extern    vector < vector<Str_item_Json> >			  g_json_item_data;// Item information is stored on the device.
extern vector <Str_remote_point> m_remote_point_data;  // Values of remote Tstat points inside the mini panel.
extern vector <Str_tstat_setpoint> Tstat_Setpoint_data;  // New Tstat8 setpoint table. The old one could no longer be changed.
extern Str_Setting_Info s_Basic_Setting;
extern Str_Setting_Info Device_Basic_Setting;
extern Str_Email_point  Device_Email_Point;
extern Str_Wireguard_point Device_Wireguard_Point;
extern Str_Gsm_status_point Device_Gsm_Status_Point;
extern Str_Mqtt_point Device_Mqtt_Point;
extern Str_Snmp_point Device_Snmp_Point;
extern Str_MISC Device_Misc_Data;
extern Str_MISC s_Device_Misc_Data;

extern Str_Special Device_Special_Data;
extern char m_at_write_buf[100];
extern char m_at_read_buf[450];

extern Monitor_Block m_monitor_block;
extern Str_Monitor_data_header m_monitor_head;
extern char picture_data_buffer[400]; // Stores the data of each picture packet.
extern Str_picture_header m_picture_head; // Picture transfer header. The structure is the same as the monitor header.
extern int Monitor_Input__Data[14][1000];
extern unsigned char weeklt_time_schedule[BAC_SCHEDULE_COUNT][WEEKLY_SCHEDULE_SIZE + 1];
extern unsigned char program_code[BAC_PROGRAM_ITEM_COUNT][2000];// Temporarily set to 2000.
extern int program_code_length[BAC_PROGRAM_ITEM_COUNT];

extern int controller_counter ; // Records scanned child nodes.
extern CString bac_cs_mac;
extern CString bac_cs_device_id;
//extern CString bac_cs_vendor_id;
extern HANDLE CM5_hThread;
extern HANDLE CM5_UI_Thread;
extern DWORD nThreadID_x;
extern DWORD cm5_nThreadID;
extern int g_protocol;
//to flag ,call new ,old IDE
extern int g_new_old_IDE;
extern int g_bac_read_type;
extern bool g_bac_need_read_setting;  // On the first click, read the Setting data and decide whether labels need to change.
extern HANDLE click_read_thread;
extern HANDLE BACnet_read_thread;
extern HANDLE BACnet_abort_read_thread;
extern bool bac_net_initial_once;
extern unsigned char my_ip[4];

extern CDialog *pDialog[WINDOW_TAB_COUNT];
extern CDialog *DebugWindow;
extern CDialog *T3000LogWindow;
extern CDialog *Tcp_Server_Window;
extern CString PrintText[1000];
extern CString g_Print;
extern HWND h_debug_window;
extern unsigned long timesec1970;
extern unsigned long timestart;
extern bool range_cancel;// Tracks whether the Range dialog saved normally: 0 if it did, 1 otherwise.
extern int connect_invoke_id ;
//extern bool connect_replay ;
extern BACNET_OBJECT_PROPERTY_VALUE receive_object_value;  /* for bacapp printing */
extern bool bac_show_alarm_window ;	//used for judge whether need to show the alarm window.
extern bool bac_select_device_online ; // Checks whether the selected BACnet device is online.
extern SOCKET h_Broad;
extern SOCKADDR_IN h_siBind;
extern SOCKADDR_IN h_bcast;

extern vector <int> exsit_panel_number;

extern Point_Data_str digital_last_data[MAX_POINTS_IN_MONITOR];
extern Data_Time_Match * digital_data_point[MAX_POINTS_IN_MONITOR];
extern Data_Time_Match * analog_data_point[MAX_POINTS_IN_MONITOR];
extern int analog_data_max_value[MAX_POINTS_IN_MONITOR];
extern int analog_data_min_value[MAX_POINTS_IN_MONITOR];
extern int digital_data_count[MAX_POINTS_IN_MONITOR];	// Records how much data the digital-data pointer holds.
extern int analog_data_count[MAX_POINTS_IN_MONITOR];
extern int get_data_count ;
extern int monitor_analog_count ;	// Temporarily holds the monitor analog and digital counts.
extern int monitor_digital_count ;
extern Data_Time_Match * temp_analog_data[MAX_POINTS_IN_MONITOR];
extern int SEND_COMMAND_DELAY_TIME ;
extern bool TCP_Server_Running ;
extern bool Gsm_communication ;	// Reading a remote device over GSM needs special handling in many places. Do not refresh too often.
extern CString SaveConfigFilePath;
extern CString LoadConfigFilePath;
extern CString FinalSaveProgPath;
extern vector<ALL_LOCAL_SUBNET_NODE> g_Vector_Subnet;
extern vector<ALL_LOCAL_SUBNET_NODE> g_Scan_Vector_Subnet;
extern ipaddress_info g_ipaddress_info;
extern int get_ping_ip_network ;
extern int mul_ping_flag ;
extern vector<Reg_Infor> g_Vector_Write_Error;
extern CString g_strStartInterface_config;
extern CString	g_configfile_path;
extern bool need_read_bacnet_graphic_label_flag;
extern bool read_write_bacnet_config ;	// Do not refresh the list while reading or writing BACnet config.

extern int g_SleepTimeForConfig;
extern vector <Tstat_Input_Struct> m_tstat_input_data;

extern vector <Tstat_Output_Struct> m_tstat_output_data;
extern CString analog_range[11];
extern CString analog_range_TSTAT6[15];
extern CString INPUT_FUNS[13];
extern CString Interlock[6];
extern CString ONTPUT_FUNS[];

extern CString OUTPUT_RANGE5[3];
extern CString OUTPUT_RANGE45[4];
extern CString OUTPUT_ANRANGE6[];
extern CString OUTPUT_ANRANGE[];


extern AddressMap TSTAT_6_ADDRESS[2000];
extern AddressMap TSTAT_5EH_LCD_ADDRESS[2000];
extern AddressMap TSTAT_5ABCDFG_LED_ADDRESS[2000];

extern AddressMap T3_8AI8AO[T3_REG_TOTAL_COUNT];
extern AddressMap T3_8AI16O[T3_REG_TOTAL_COUNT];
extern AddressMap T3_32AI[T3_REG_TOTAL_COUNT];
extern AddressMap T3_Performance[T3_REG_TOTAL_COUNT];
extern AddressMap T3_4AO[T3_REG_TOTAL_COUNT];
extern AddressMap T3_6CT[T3_REG_TOTAL_COUNT];
extern AddressMap T3_28IN[T3_REG_TOTAL_COUNT];
extern AddressMap T3_RTD[T3_REG_TOTAL_COUNT];
extern AddressMap T3_8I13O[T3_REG_TOTAL_COUNT];

extern int current_building_protocol;
extern int current_building_comport;
extern int current_building_baudrate;
extern int current_building_ip;
extern int current_building_ipport;

extern int m_user_level;

extern CString Statuspanel;   // Show panels 2-3 on the status bar.

extern CString CS3000_INPUT_RANGE[4];
extern BOOL g_NEED_MULTI_READ;
extern CString STRING_SWITCH_STATUS[3];

extern vector <IspModeInfo> g_isp_device_info;
extern IspModeInfo need_isp_device;
extern vector<Registers_Infor> g_vectRegisters;
extern CString g_cstring_ini_path;
extern CString g_trendlog_ini_path; // One config file per serial number, so the config file does not grow too large.
extern unsigned char product_sort_way;		//0 default   1 by connection      2 bu floor
extern BOOL g_fresh_Graphic;
extern bool b_stop_read_grp_label;		// Stop reading the next group when a group label is empty.
extern bool b_stop_read_tstat_schedule;	    // Stop reading the next Tstat when an empty Tstat is read.

extern Global_Calibration_Module   g_calibration_module_data;
 extern CDialog *g_Draw_dlg;
extern unsigned int g_progress_persent ;	// Progress percent shown on the global status bar.
extern int input_item_limit_count;	// Number of inputs to show. Do not use the vector size.
extern int output_item_limit_count;	// Number of outputs to show. Do not use the vector size.
extern int variable_item_limit_count;	// Number of variables to show. Do not use the vector size.
extern int program_item_limit_count ;
extern int controller_item_limit_count ;
extern int screen_item_limit_count ;

extern Str_out_point m_temp_output_data[BAC_OUTPUT_ITEM_COUNT];
extern Str_in_point m_temp_Input_data[BAC_INPUT_ITEM_COUNT];
extern Str_variable_point m_temp_variable_data[BAC_VARIABLE_ITEM_COUNT];
extern Str_variable_point m_temp_pvar_data[BAC_PVAR_ITEM_COUNT];
extern Str_program_point m_temp_program_data[BAC_PROGRAM_ITEM_COUNT];
extern Str_array_point m_temp_array_data[BAC_ARRAY_ITEM_COUNT];
extern Str_controller_point m_temp_controller_data[BAC_PID_COUNT];
extern Control_group_point m_temp_screen_data[BAC_SCREEN_COUNT];
extern Str_weekly_routine_point m_temp_weekly_data[BAC_SCHEDULE_COUNT];
extern Str_annual_routine_point m_temp_annual_data[BAC_HOLIDAY_COUNT];
extern Str_monitor_point m_temp_monitor_data[BAC_MONITOR_COUNT];
extern Alarm_point	 m_temp_alarmlog_data[BAC_ALARMLOG_COUNT];
extern int b_pause_refresh_tree; // Global flag: whether the main thread refreshes network data.
extern int b_building_management_flag ;// Another virtual-control mode. Yes stops background scan and refresh.
extern int debug_item_show;

extern char monitor_database_flag[24];   // Marks which database rows to delete. 1 means delete.
extern int Station_NUM;
extern bool monitor_ignore_enable ;
extern int monitor_ignore_max_value ;
extern int monitor_ignore_min_value ;
extern int persent_array_count;
extern	unsigned int old_tx_count;
extern int flash_multi_auto ; // Controls automatic operation of multi-device flashing.
extern unsigned int T3000_Version ; // T3000 version number.
extern HANDLE read_each_485_fun_thread ;
extern bool hide_485_progress ;
extern bool new_device_support_mini_ui;

extern int flag_auto_scroll ; // Set to 1 when the customer chooses specific X-axis events. Otherwise show the newest data.
extern int graphic_last_scale_type ; // Stores the last valid X-axis scale.
extern unsigned int graphic_last_time_value; // Time last viewed on the X axis.
extern int auto_local_ip ; // Automatically scan using every local IP port.
extern CString local_ip_scan_address; // Bind the local IP address.
extern const CString c_strBaudate[NUMBER_BAUDRATE];
#pragma endregion For_bacnet

extern int global_interface; // Marks which global view is active, mainly Input or Output.
extern bool b_remote_connection;  // Global flag for special handling of a remote device.
extern bool refresh_tree_status_immediately ;	// When set true, refresh immediately instead of waiting for the next cycle. Used when an IP or status has just changed.
extern unsigned int remote_connect_serial_number; // Serial number of the remote connection.
extern char ptpLoginName[30];	// Account and password of the remote connection.
extern char ptpLoginPassword[20];

extern refresh_net_device device_same_panel_1;
extern refresh_net_device device_same_panel_2;

extern refresh_net_device device_id_data_1;
extern refresh_net_device device_id_data_2;

extern refresh_net_device device_ip_conflict_1;
extern refresh_net_device device_ip_conflict_2;

extern bool edit_confilct_mode ;

extern bool scaning_mode ;

extern int isp_mode_error_code ;

extern		bool isp_mode_is_cancel ;
extern bool isp_mode_firmware_auto;
extern CString isp_mode_detect_firmware_path;

extern HANDLE hwait_scan_thread;

extern unsigned char nDefaultDisplayType;
extern unsigned char nDefaultTextPlace;
extern unsigned char nDefaultIconSize;
extern COLORREF	  nDefaultclrTxt;

extern int bacnet_view_number;
extern int input_item_select_for_range;

extern bitset<65536*3> read_analog_package;  // Records which analog trend-log packets have been stored.
extern bitset<65536*3> read_dig_package;     // Records which digital trend-log packets have been stored.
extern unsigned char m_dialog_signal_type;
extern int graphic_view_index ;
extern CString grapgic_view_name[3];
extern bool graphic_view_visible[14];
extern CString bacnet_message_input_title;
extern CString bacnet_message_return_string;  // Input string that was received.
extern pidname_map product_map;
extern pid_reglist_map product_reglist_map;
extern bool offline_mode ; // Global offline-mode flag.
extern CString offline_prg_path;   // Path where the offline-mode program is saved.
extern bac_mstp_com g_mstp_com; // Global MSTP COM-port connection state.
extern bool custom_bacnet_register_listview;
extern bool n_wifi_connection;  // Switch for background list refresh.
extern int MODE_SUPPORT_PTRANSFER; // 1 means BIP private transfer is supported.
extern bool initial_bip ;
extern Str_modbus_reg bacnet_to_modbus_struct; // Structure used when converting BACnet to Modbus.
extern vector <str_bacnet_rp_info> standard_bacnet_data; // Storage for standard BACnet read and write variables.
extern vector <str_segmented_bacnet_rp_info> segmented_bacnet_data;
extern panelname_map g_panelname_map;
extern bacnet_instance_reg_map g_bacnet_reg_ins_map;  // Selects which two bytes store each instance. The handling differs by product.
extern connect_Info system_connect_info;
extern CString HolLable[BAC_HOLIDAY_COUNT]; // Used to fill drop-down lists dynamically.
extern int m_special_customer ;      // Customer-defined T3000 name. 1 means CPR_Bestek.
extern CString cs_special_name;         // Name that should be changed to match.
extern unsigned char n_ignore_sync_time;  // Whether time synchronization is ignored.
extern unsigned int last_ignore_sync_time;  // Time when Ignore time sync was last clicked, for example to remind again after 3 days.
extern unsigned char check_revert_daxiaoduan; // Whether endianness must be swapped. Normal old firmware does not swap.
extern int n_read_product_type ; // These three variables select which registers Modbus reads for BACnet data.
extern int n_read_list_flag ; // Which object to read, for example Input or Output.
extern int n_read_item_index ; // Which item to read, for example the time of Schedule 3. Do not use weekly_list because the screen value changes easily.
extern unsigned int DEBUG_DELAY_TIME ; // Wi-Fi delay used for test and debug.
extern CString bacnet_string; // String waiting to be parsed.

extern vector < FloorInfo> bm_floor;
extern vector < RoomInfo> bm_room;
extern CString T3_chip_name;
extern unsigned int T3_chip_type;
extern unsigned char daylight_start_month;
extern unsigned char daylight_start_day;
extern unsigned char daylight_end_month;
extern unsigned char daylight_end_day;
extern short gsp_invoke;
extern int gsp_invoke_instance[256];
extern device_io_status select_device_io_status;
extern vector <Str_BM_IO> m_bm_io_data;
extern vector <Str_product_io_count> m_product_iocount;  // Stores how many I/O points each device type has.
extern vector <Str_online_serialnumber> m_online_serial; // Online devices, used for the dynamic menu.
extern bool Bacnet_debug_fileRead;
extern bool bacnetIpDataRead;

extern unsigned int DYNAMIC_INPUT_ITEM_COUNT ;
extern unsigned int DYNAMIC_OUTPUT_ITEM_COUNT ;
extern unsigned int DYNAMIC_VARIABLE_ITEM_COUNT ;
extern bool enable_trendlog_background_read ; // Whether background trend-log reading is enabled.
extern bool enable_pvar ; // Only ESP firmware above 66.4 has this feature.


