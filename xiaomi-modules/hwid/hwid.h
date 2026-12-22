
#ifndef __HWID_H__
#define __HWID_H__
#define MAX_PRODUCT_SIZE            16
#define MAX_REVIRSION_SIZE          8
#define MAX_COUNTRY_SIZE            8
#define HW_MAJOR_VERSION_SHIFT      16
#define HW_MINOR_VERSION_SHIFT      0
#define HW_COUNTRY_VERSION_SHIFT    20
#define HW_BUILD_VERSION_SHIFT      16
#define HW_MAJOR_VERSION_MASK       0xFFFF0000
#define HW_MINOR_VERSION_MASK       0x0000FFFF
#define HW_COUNTRY_VERSION_MASK     0xFFF00000
#define HW_BUILD_VERSION_MASK       0x000F0000
typedef enum {
	CountryCN = 0x00,
	CountryGlobal = 0x01,
	CountryIndia = 0x02,
	INVALID = 0x03,
	CountryIDMax = 0x7FFFFFFF
} CountryType;
const char *product_name_get(void);
uint32_t get_hw_version_platform(void);
uint32_t get_hw_country_version(void);
uint32_t get_hw_version_major(void);
uint32_t get_hw_version_minor(void);
uint32_t get_hw_version_build(void);
uint32_t get_hw_id_value(void);
const char *get_hw_version(void);
#endif

