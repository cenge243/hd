
#ifndef __sstime_H__
#define __sstime_H__

#include <NTPClient.h>
#include <WiFiUdp.h>
#include "config.h"

String getNtpTime();
void refreshTime(unsigned long now);

#endif