#ifndef DBUS_H
#define DBUS_H
#include "main.h"
typedef struct {
    int16_t ch[4];   /* 右x 右y 左y 左x，已减 1024 */
    uint8_t s1, s2;  /* 1上 2中 3下（实测确认） */
    int16_t wheel;
} RC_t;
extern volatile uint32_t dbus_cnt;
extern volatile uint16_t dbus_size;
extern RC_t rc;
extern volatile uint32_t dbus_tick;
void    DBUS_Start(void);
void    DBUS_Decode(uint8_t *b, RC_t *r);
uint8_t DBUS_Online(void);
#endif
