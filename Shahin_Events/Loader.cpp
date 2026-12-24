#include "Shahin_Events/Loader.h"
#include "Shahin_Events/Events.h"
#include <fstream>
#include <iostream>

bool Loader::loadInputFile(const std::string& filename,
                           Config& outConfig,
                           Array<Counter*>& outCounters,
                           Array<InitialProduct>& outProducts,
                           EventList& outEvents,
                           DistanceTable<int>* outDistances)
{
    std::ifstream in(filename.c_str());
    if (!in.is_open()) {
        std::cerr << "Error: cannot open input file '" << filename << "'\n";
        return false;
    }

    int N = 0, pay = 0, bag = 0, pe = 0, ps = 0;
    if (!(in >> N >> pay >> bag >> pe >> ps)) {
        std::cerr << "Error: invalid header line.\n";
        return false;
    }

    for (int i = 0; i < N; ++i) {
        char typ = 'S';
        int ot = 0, ba = 0, bd = 0;
        if (!(in >> typ >> ot >> ba >> bd)) {
            std::cerr << "Error: invalid counter line " << (i + 1) << ".\n";
            return false;
        }
        CounterType cType = (typ == 'E' || typ == 'e') ? EXPRESS_COUNTER : STANDARD_COUNTER;
        outCounters.append(new Counter(i + 1, cType, ot, ba, bd));
    }

    int autoE = 0;
    if (!(in >> autoE)) {
        std::cerr << "Error: missing AutoE.\n";
        return false;
    }
    outConfig.setCounterCount(N);
    outConfig.setDurations(pay, bag, pe, ps);
    outConfig.setAutoEscalateAfter(autoE);

    int P = 0;
    if (!(in >> P)) {
        std::cerr << "Error: missing product count P.\n";
        return false;
    }
    for (int i = 0; i < P; ++i) {
        InitialProduct prod;
        if (!(in >> prod.id >> prod.name >> prod.category >> prod.price >> prod.stock)) {
            std::cerr << "Error: invalid product line " << (i + 1) << ".\n";
            return false;
        }
        outProducts.append(prod);
    }

    int M = 0;
    if (!(in >> M)) {
        std::cerr << "Error: missing event count M.\n";
        return false;
    }

    for (int i = 0; i < M; ++i) {
        char code = 0;
        if (!(in >> code)) {
            std::cerr << "Error: unexpected EOF at event " << (i + 1) << ".\n";
            return false;
        }

        if (code == 'C') {
            char typ = 'R';
            int ts = 0, id = 0, k = 0;
            in >> typ >> ts >> id >> k;
            CheckInEvent::CartItem* items = (k > 0) ? new CheckInEvent::CartItem[k] : nullptr;
            for (int j = 0; j < k; ++j)
                in >> items[j].productId >> items[j].quantity;
            outEvents.enqueue(new CheckInEvent(ts, typ, id, k, items));
        } else if (code == 'L') {
            int ts = 0, id = 0;
            in >> ts >> id;
            outEvents.enqueue(new LeaveEvent(ts, id));
        } else if (code == 'U') {
            int ts = 0, id = 0;
            in >> ts >> id;
            outEvents.enqueue(new UrgentEvent(ts, id));
        } else if (code == 'A') {
            int ts = 0, pid = 0, price = 0, stock = 0;
            std::string name, cat;
            in >> ts >> pid >> name >> cat >> price >> stock;
            outEvents.enqueue(new AddProductEvent(ts, pid, name, cat, price, stock));
        } else if (code == 'D') {
            int ts = 0, pid = 0;
            in >> ts >> pid;
            outEvents.enqueue(new DeleteProductEvent(ts, pid));
        } else if (code == 'M') {
            int ts = 0, pid = 0, price = 0, stock = 0;
            in >> ts >> pid >> price >> stock;
            outEvents.enqueue(new UpdateProductEvent(ts, pid, price, stock));
        } else if (code == 'R') {
            int ts = 0, pid = 0, qty = 0;
            in >> ts >> pid >> qty;
            outEvents.enqueue(new RestockProductEvent(ts, pid, qty));
        } else if (code == 'F') {
            int ts = 0, pid = 0;
            in >> ts >> pid;
            outEvents.enqueue(new FindByIdEvent(ts, pid));
        } else if (code == 'G') {
            int ts = 0;
            std::string name;
            in >> ts >> name;
            outEvents.enqueue(new FindByNameEvent(ts, name));
        } else if (code == 'O') {
            int ts = 0;
            char key = 'P', order = 'A';
            in >> ts >> key >> order;
            outEvents.enqueue(new SortReportEvent(ts, key, order));
        } else if (code == 'Z') {
            int ts = 0;
            in >> ts;
            outEvents.enqueue(new UndoEvent(ts));
        } else {
            std::cerr << "Warning: unknown event code '" << code << "' skipped.\n";
        }
    }

    // Switch mode: N lines of N distances follow the events.
    if (outDistances) {
        outDistances->reset(N);
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j) {
                int d = 0;
                if (!(in >> d) || d < 0 || (i == j && d != 0)) {
                    std::cerr << "Error: missing or invalid distance table.\n";
                    return false;
                }
                outDistances->append(d);
            }
    }

    return true;
}
