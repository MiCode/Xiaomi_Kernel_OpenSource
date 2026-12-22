#ifndef __MIBBR_CONFIG_H__
#define __MIBBR_CONFIG_H__

int bbr_config_init(void);
void mibbr_config_exit(void);
bool is_mibbr_white_app(int uid);

#endif /* __MIBBR_CONFIG_H__*/