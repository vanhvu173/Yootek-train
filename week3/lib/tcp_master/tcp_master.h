#ifndef TCP_MASTER_H
#define TCP_MASTER_H

#include <Arduino.h>
#include <IPAddress.h>

void tcp_master_init(const char* ssid, const char* password);
void tcp_master_update();
void tcp_master_read_regs(IPAddress serverIp, uint16_t startAddr, uint16_t* buffer, uint16_t count);

#endif