// Owner: Eyad
// Task: Configuration Constants & Service Time Formula (T6c)
// File: Shared/Config.h

#ifndef CONFIG_H
#define CONFIG_H

#include "Eyad_Engine/CounterTypes.h"

class Config {
private:
    int counterCount;       // N
    int paymentDuration;    // PAY
    int baggingDuration;    // BAG
    int expressPerItem;     // PE
    int standardPerItem;    // PS
    int autoEscalateAfter;  // AutoE

public:
    Config()
        : counterCount(0), paymentDuration(0), baggingDuration(0),
          expressPerItem(0), standardPerItem(0), autoEscalateAfter(0) {}

    // ---- setters: used by the Loader only ----
    void setCounterCount(int n)       { counterCount = n; }
    void setDurations(int pay, int bag, int pe, int ps) {
        paymentDuration = pay;
        baggingDuration = bag;
        expressPerItem  = pe;
        standardPerItem = ps;
    }
    void setAutoEscalateAfter(int a)  { autoEscalateAfter = a; }

    // ---- getters ----
    int getCounterCount() const       { return counterCount; }
    int getPaymentDuration() const    { return paymentDuration; }
    int getBaggingDuration() const    { return baggingDuration; }
    int getExpressPerItem() const     { return expressPerItem; }
    int getStandardPerItem() const    { return standardPerItem; }
    int getAutoEscalateAfter() const  { return autoEscalateAfter; }

    // Per-item scanning time of a counter type.
    int perItemDuration(CounterType type) const {
        return (type == EXPRESS_COUNTER) ? expressPerItem : standardPerItem;
    }

    // Service Time = PAY + BAG + acceptedItems * perItem
    int serviceTime(CounterType type, int acceptedItems) const {
        return paymentDuration + baggingDuration
             + acceptedItems * perItemDuration(type);
    }
};

#endif
