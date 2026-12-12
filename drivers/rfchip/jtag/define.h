#ifndef _DEFINE_H_
#define _DEFINE_H_


/////////////operation result and feedback byte and uart msg/////////////
#define   FAIL                         0x00
#define   SUCCESS                      0x01
#define   INVALID                      0x02
#define   NoResult                     0xff
#define   SuccessByte                  0x1b
#define   FailByte                     0x1c
#define   CommErrorByte                0x1d
#define   InvalidByte                  0x1e

#define   Idle_Msg                     0x00
#define   EnterProgram_Msg             0x30
#define   CheckIDCode_Msg              0x31
#define   ProgramBscanRegister_Msg     0x32
#define   EnableProgram_Msg            0x33
#define   EraseDevice_Msg              0x34
#define   ReadStatusBit_Msg            0x35
#define   InitAddress_Msg              0x36
#define   Program1Row_Msg              0x37
#define   ProgramUserCode_Msg          0x38
#define   ReadIncrRti_Msg              0x39
#define   Verify1Row_Msg               0x3a
#define   VerifyUserCode_Msg           0x3b
#define   ProgramDoneBit_Msg           0x3c
#define   SecureDevice_Msg             0x3d
#define   ExitProgram_Msg              0x3e
////////////////JTAG pin state table//////////////////
#define RESET      0x00
#define IDLE       0x01
#define IRPAUSE    0x02
#define DRPAUSE    0x03
#define SHIFTIR    0x04
#define SHIFTDR    0x05
#define DRCAPTURE  0x06


typedef struct
{
/*** JTAG state machine transistion table ***/
uint8_t CurState;/*** From this state ***/
uint8_t NextState;/*** Step to this state ***/
uint8_t Pattern;/*** The pattern of TMS ***/
uint8_t Pulses;/*** The number of steps ***/
} JTAGState;

JTAGState JTAGStateTable[25]=
{
  {DRPAUSE,  SHIFTDR,  0x80,  2},
  {IRPAUSE,  SHIFTIR,  0x80,  2},
  {SHIFTIR,  IRPAUSE,  0x80,  2},
  {SHIFTDR,  DRPAUSE,  0x80,  2},
  {DRPAUSE,  IDLE,     0xC0,  3},
  {IRPAUSE,  IDLE,     0xC0,  3},
  {RESET,    IDLE,     0x00,  1},
  {RESET,    DRPAUSE,  0x50,  5},
  {RESET,    IRPAUSE,  0x68,  6},
  {IDLE,     RESET,    0xE0,  3},
  {IDLE,     DRPAUSE,  0xA0,  4},
  {IDLE,     IRPAUSE,  0xD0,  5},
  {DRPAUSE,  RESET,    0xF8,  5},
  {DRPAUSE,  IRPAUSE,  0xF4,  7},
  {DRPAUSE,  DRPAUSE,  0xE8,  6},
  {IRPAUSE,  RESET,    0xF8,  5},
  {IRPAUSE,  DRPAUSE,  0xE8,  6},
  {IRPAUSE,  SHIFTDR,  0xE0,  5},
  {SHIFTIR,  IDLE,     0xC0,  3},
  {SHIFTDR,  IDLE,     0xC0,  3},
  {RESET,    RESET,    0xFC,  6},
  {DRPAUSE,  DRCAPTURE,0xE0,  4},
  {DRCAPTURE,DRPAUSE,  0x80,  2},
  {IDLE,     DRCAPTURE,0x80,  2},
  {IRPAUSE,  DRCAPTURE,0xE0,  4}
};

#endif