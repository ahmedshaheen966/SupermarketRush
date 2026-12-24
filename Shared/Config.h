#ifndef CONFIG_H
#define CONFIG_H

#include "Eyad_Engine/CounterTypes.h"

class Config {
private:
    int counterCount;
    int paymentDuration;
    int baggingDuration;
    int expressPerItem;
    int standardPerItem;
    int autoEscalateAfter;

public:
    Config()
        : counterCount(0), paymentDuration(0), baggingDuration(0),
          expressPerItem(0), standardPerItem(0), autoEscalateAfter(0) {}

    void setCounterCount(int n)       { counterCount = n; }
    void setDurations(int pay, int bag, int pe, int ps) {
        paymentDuration = pay;
        baggingDuration = bag;
        expressPerItem  = pe;
        standardPerItem = ps;
    }
    void setAutoEscalateAfter(int a)  { autoEscalateAfter = a; }

    int getCounterCount() const       { return counterCount; }
    int getPaymentDuration() const    { return paymentDuration; }
    int getBaggingDuration() const    { return baggingDuration; }
    int getExpressPerItem() const     { return expressPerItem; }
    int getStandardPerItem() const    { return standardPerItem; }
    int getAutoEscalateAfter() const  { return autoEscalateAfter; }

    int perItemDuration(CounterType type) const {
        return (type == EXPRESS_COUNTER) ? expressPerItem : standardPerItem;
    }

    int serviceTime(CounterType type, int acceptedItems) const {
        return paymentDuration + baggingDuration
             + acceptedItems * perItemDuration(type);
    }
};

#endif
