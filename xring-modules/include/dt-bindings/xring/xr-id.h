#ifndef __XR_ID_H__
#define __XR_ID_H__

/********SOC Short Code***********/
#define SOC_O1      0x01
#define SOC_O3      0x03

/********Batch Number Code********/
#define ES_TYPE     0x00
#define CS_TYPE     0x01
#define EC_TYPE     0x02

// xring_o1 chipId
#define O1_ES_CHIPID  ((SOC_O1<<3) | ES_TYPE)
#define O1_CS_CHIPID  ((SOC_O1<<3) | CS_TYPE)
#define O1_EC_CHIPID  ((SOC_O1<<3) | EC_TYPE)

// xring_o3 chipId
#define O3_ES_CHIPID  ((SOC_O3<<3) | ES_TYPE)
#define O3_CS_CHIPID  ((SOC_O3<<3) | CS_TYPE)
#define O3_EC_CHIPID  ((SOC_O3<<3) | EC_TYPE)

#endif
