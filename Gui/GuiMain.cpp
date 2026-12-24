// GUI front end (Windows GDI+, rendering only). Uses the SAME engine as main.cpp
// and only reads the team's own data structures after each Simulator::step().
#include "Shared/Config.h"
#include "Eyad_Engine/Simulator.h"
#include "Eyad_Engine/Counter.h"
#include "Eyad_Engine/Cleanup.h"
#include "Shahin_Events/EventList.h"
#include "Shahin_Events/Loader.h"
#include "Shahin_Events/OutputWriter.h"
#include "Shahin_Events/SimContext.h"
#include "Khattab_Customers/Customer.h"
#include "Khattab_Customers/CustomerRegistry.h"
#include "Khattab_Customers/CheckoutQueues.h"
#include "Kareem_Products/TransactionManager.h"
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <objidl.h>
#include <gdiplus.h>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <cwchar>
#ifdef _MSC_VER
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#endif
using namespace Gdiplus;

static const int W = 1040, H = 880, LOW_STOCK = 5;

struct App {
    Simulator* sim; Array<Counter*>* counters; CheckoutQueues* queues;
    StoreInventory* inventory; TransactionManager* transactions;
    bool playing = false, finished = false, written = false, dragging = false;
    int speed = 4;                       // 1..10
    int invScroll = 0, histScroll = 0, maxStock = 1;
    void (*writeOutput)(App&) = nullptr;
    void* context = nullptr;
};
static App app;

// ---------- drawing helpers ----------
static Color rgb(unsigned v) { return Color(255, (v >> 16) & 255, (v >> 8) & 255, v & 255); }

static void box(Graphics& g, float x, float y, float w, float h, unsigned fill, unsigned line,
                float r = 7, bool dashed = false) {
    GraphicsPath p; float d = 2 * r;
    p.AddArc(x, y, d, d, 180, 90); p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90); p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
    SolidBrush b(rgb(fill)); g.FillPath(&b, &p);
    Pen pen(rgb(line), 1.2f); if (dashed) pen.SetDashStyle(DashStyleDash);
    g.DrawPath(&pen, &p);
}

static void text(Graphics& g, const wchar_t* s, float x, float y, float size = 12,
                 unsigned color = 0x222222, bool bold = false) {
    FontFamily f(L"Segoe UI");
    Font font(&f, size, bold ? FontStyleBold : FontStyleRegular, UnitPixel);
    SolidBrush b(rgb(color));
    g.DrawString(s, -1, &font, PointF(x, y), &b);
}

static void chip(Graphics& g, Customer* c, float x, float y, float w) {
    wchar_t s[64];
    swprintf(s, 64, L"#%d \u00B7 %d item%ls", c->getID(), c->getNumItems(), c->getNumItems() == 1 ? L"" : L"s");
    box(g, x, y, w, 22, c->isExpress() ? 0xFADBD8 : 0xDCE6FB, c->isExpress() ? 0xD9807A : 0x8FA8E0, 4);
    text(g, s, x + 4, y + 3, 11);
}

// ---------- sections ----------
static void drawHeader(Graphics& g) {
    wchar_t s[200];
    box(g, 10, 10, W - 20, H - 20, 0xFFFFFF, 0xBBBBBB, 10);
    box(g, 10, 10, W - 20, 36, 0x5FB3C6, 0x5FB3C6, 10);
    swprintf(s, 200, L"Supermarket Rush \u2014 Timestep %d%ls", app.sim->getCurrentTime(),
             app.finished ? (app.written ? L"  (finished, output written)" : L"  (finished, OUTPUT NOT WRITTEN)") : L"");
    text(g, s, 22, 17, 17, 0xFFFFFF, true);
    int regular = app.queues->holdingCount();
    for (int i = 0; i < app.counters->size(); ++i)
        regular += (*app.counters)[i]->getLine().size() + ((*app.counters)[i]->getIncoming() ? 1 : 0);
    swprintf(s, 200, L"Express waiting: %d      Regular waiting: %d      In-Service: %d      Done: %d      Revenue: %d",
             app.queues->expressCount(), regular, app.sim->getInServiceCount(),
             app.sim->getDoneCount(), app.transactions->getRevenue());
    text(g, s, 22, 53, 12);
    if (app.sim->isSwitching()) {
        swprintf(s, 200, L"Switch mode (waited > %d)   Switches: %d", app.sim->getThreshold(), app.sim->getSwitchCount());
        text(g, s, 700, 53, 12, 0x6C3FA0, true);
    }
}

static void drawCounters(Graphics& g) {
    box(g, 20, 76, 1000, 260, 0xFFFFFF, 0xCCCCCC);
    text(g, L"Checkout Counters", 30, 84, 14, 0x222222, true);
    int n = app.counters->size();
    float step = 980.0f / (n > 5 ? n : 5), w = step - 10;
    for (int i = 0; i < n; ++i) {
        Counter* c = (*app.counters)[i];
        float x = 30 + i * step;
        wchar_t title[64], l1[64] = L"", l2[64] = L"";
        swprintf(title, 64, L"Counter %d (%ls)", c->getNumber(), c->isExpressCounter() ? L"Express" : L"Standard");
        unsigned fill = 0xFFFFFF, line = 0x999999;
        if (c->isBusy()) {
            fill = 0xF9DFB5; line = 0xD9A95B;
            swprintf(l1, 64, L"BUSY \u2014 customer %d", c->getCurrentCustomer()->getID());
            swprintf(l2, 64, L"until t = %d", c->getServiceEnd());
        } else if (c->getIncoming()) {
            fill = 0xE8DAF5; line = 0x9B72C4;
            swprintf(l1, 64, L"Customer %d walking", c->getIncoming()->getID());
            swprintf(l2, 64, L"arrives t = %d", c->getArrivalTime());
        } else if (c->isFree()) {
            fill = 0xDCF0DA; line = 0x8CC58A; swprintf(l1, 64, L"FREE");
        } else if (c->isOnBreak()) {
            fill = 0xE2E2E2; line = 0x999999; swprintf(l1, 64, L"ON BREAK");
            swprintf(l2, 64, L"until t = %d", c->getBreakEnd());
        } else {
            swprintf(l1, 64, L"NOT OPEN");
            swprintf(l2, 64, L"opens at t = %d", c->getOpenTime());
        }
        g.SetClip(RectF(x - 1, 105, w + 2, 228));
        box(g, x, 106, w, 62, fill, line, 7, !c->isOpen());
        text(g, title, x + 5, 111, n > 5 ? 10.f : 12.f, 0x222222, true);
        text(g, l1, x + 5, 130, 11); text(g, l2, x + 5, 146, 11);
        text(g, L"Queue", x + 3, 176, 11, 0x222222, true);
        int shown = 0, total = c->getLine().size();
        c->getLine().forEach([&](Customer* cu) {
            if (shown < 5) chip(g, cu, x, 194 + 25.0f * shown++, w - 8);
        });
        wchar_t more[32];
        if (total == 0) text(g, c->isOpen() ? L"(empty)" : L"(none)", x + 3, 194, 11, 0x888888);
        if (total > shown) { swprintf(more, 32, L"+%d more", total - shown); text(g, more, x + 3, 318, 10, 0x666666); }
        g.ResetClip();
    }
}

static void drawExpress(Graphics& g) {
    box(g, 20, 346, 1000, 66, 0xFFFFFF, 0xCCCCCC);
    text(g, L"Express Priority Queue  (next customer to serve is on the left)", 30, 354, 14, 0x222222, true);
    int n = app.queues->expressCount();
    if (n == 0) { text(g, L"(empty)", 30, 382, 11, 0x888888); return; }
    Customer** list = new Customer*[n];
    int got = app.queues->getExpressInOrder(list, n), shown = got > 9 ? 9 : got;
    for (int i = 0; i < shown; ++i) chip(g, list[i], 30 + i * 102.0f, 380, 94);
    if (got > shown) { wchar_t s[32]; swprintf(s, 32, L"+%d", got - shown); text(g, s, 952, 383, 12); }
    delete[] list;
}

static void drawInventory(Graphics& g) {
    box(g, 20, 422, 610, 340, 0xFFFFFF, 0xCCCCCC);
    text(g, L"Inventory", 30, 430, 14, 0x222222, true);
    const ProductCatalogue<StoreProduct>& cat = app.inventory->getCatalogue();
    for (int i = 0; i < cat.size(); ++i)
        if (cat.at(i)->getStock() > app.maxStock) app.maxStock = cat.at(i)->getStock();
    const int rows = 10;
    if (app.invScroll > cat.size() - rows) app.invScroll = cat.size() - rows;
    if (app.invScroll < 0) app.invScroll = 0;
    if (cat.size() > rows) text(g, L"scroll with the mouse wheel", 470, 432, 10, 0x888888);
    for (int i = app.invScroll; i < cat.size() && i < app.invScroll + rows; ++i) {
        const StoreProduct* p = cat.at(i);
        float y = 460 + (i - app.invScroll) * 29.0f;
        int st = p->getStock();
        wchar_t s[64];
        swprintf(s, 64, L"%.14hs", p->getName().c_str()); text(g, s, 30, y, 12);
        box(g, 140, y, 390, 17, 0xF2F2F2, 0xD0D0D0, 4);
        if (st > 0) {
            float bw = 390.0f * st / app.maxStock; if (bw < 9) bw = 9;
            unsigned col = st <= LOW_STOCK ? 0xEFA23E : 0x8FCB9B;
            box(g, 140, y, bw, 17, col, col, 4);
        }
        swprintf(s, 64, L"%d", st); text(g, s, 540, y, 12, 0x222222, true);
        if (st == 0) text(g, L"OUT", 585, y + 1, 11, 0xC0392B, true);
        else if (st <= LOW_STOCK) text(g, L"LOW", 585, y + 1, 11, 0xC27C0E, true);
    }
}

static void drawHistory(Graphics& g) {
    box(g, 640, 422, 380, 340, 0xFFFFFF, 0xCCCCCC);
    text(g, L"Transaction History  (latest first)", 650, 430, 14, 0x222222, true);
    const int rows = 10;
    if (app.histScroll > app.transactions->getCount() - rows) app.histScroll = app.transactions->getCount() - rows;
    if (app.histScroll < 0) app.histScroll = 0;
    int i = 0;
    app.transactions->forEachLatestFirst([&](Transaction* t) {
        int row = i++ - app.histScroll;
        if (row < 0 || row >= rows) return;
        float y = 458 + row * 29.0f;
        wchar_t s[64];
        box(g, 650, y, 360, 24, 0xF7F9FA, 0xDDDDDD, 4);
        swprintf(s, 64, L"T%d", t->getNumber()); text(g, s, 658, y + 4, 12, 0x222222, true);
        swprintf(s, 64, L"cust %d  \u00B7  C%d", t->getCustomer()->getID(), t->getCounterNumber()); text(g, s, 705, y + 4, 12);
        swprintf(s, 64, L"total %d", t->getBillTotal()); text(g, s, 925, y + 4, 12, 0x222222, true);
    });
}

static void drawFooter(Graphics& g) {
    static const wchar_t* names[8] = { L"Free", L"Busy", L"On break", L"Not open",
        L"Express customer", L"Regular customer", L"Low stock", L"Out of stock" };
    static const unsigned cols[8] = { 0xDCF0DA, 0xF9DFB5, 0xE2E2E2, 0xFFFFFF, 0xFADBD8, 0xDCE6FB, 0xEFA23E, 0xCB4B4B };
    static const float xs[8] = { 34, 140, 250, 380, 500, 660, 820, 915 };
    box(g, 20, 772, 1000, 32, 0xF6F6F6, 0xCCCCCC);
    for (int i = 0; i < 8; ++i) { box(g, xs[i], 781, 13, 13, cols[i], 0x999999, 2); text(g, names[i], xs[i] + 18, 779, 11); }
    static const wchar_t* b[3] = { L"Play", L"Pause", L"Step" };
    for (int i = 0; i < 3; ++i) {
        bool on = (i == 0 && app.playing) || (i == 1 && !app.playing && !app.finished);
        box(g, 30 + i * 100.0f, 820, 88, 32, on ? 0x5FB3C6 : 0xEEEEEE, 0xAAAAAA, 15);
        text(g, b[i], 57 + i * 100.0f, 827, 13, on ? 0xFFFFFF : 0x222222, true);
    }
    text(g, L"Speed:", 350, 827, 12);
    box(g, 410, 834, 200, 5, 0xCCCCCC, 0xCCCCCC, 2);
    box(g, 410 + (app.speed - 1) * 200.0f / 9 - 8, 828, 16, 16, 0x5FB3C6, 0x3E8FA1, 8);
}

// ---------- control ----------
static void setTimer(HWND h) { KillTimer(h, 1); SetTimer(h, 1, 1650 - app.speed * 150, nullptr); }

static void stepOnce() {
    if (app.finished) return;
    if (!app.sim->isFinished()) app.sim->step();
    if (app.sim->isFinished()) { app.finished = true; app.playing = false; app.writeOutput(app); }
}

static void setSpeed(HWND h, float x) {
    int s = 1 + (int)((x - 410) * 9 / 200 + 0.5f);
    app.speed = s < 1 ? 1 : (s > 10 ? 10 : s);
    setTimer(h);
}

static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    RECT rc; GetClientRect(h, &rc);
    float sx = rc.right > 0 ? (float)rc.right / W : 1, sy = rc.bottom > 0 ? (float)rc.bottom / H : 1;
    float x = GET_X_LPARAM(lp) / sx, y = GET_Y_LPARAM(lp) / sy;
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
        if (rc.right > 0 && rc.bottom > 0) {
            Bitmap buffer(rc.right, rc.bottom);          // double buffering: no flicker
            Graphics g(&buffer);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetTextRenderingHint(TextRenderingHintAntiAlias);
            g.Clear(rgb(0xF4F4F4)); g.ScaleTransform(sx, sy);
            drawHeader(g); drawCounters(g); drawExpress(g);
            drawInventory(g); drawHistory(g); drawFooter(g);
            Graphics screen(dc); screen.DrawImage(&buffer, 0, 0);
        }
        EndPaint(h, &ps); return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_TIMER: if (app.playing) stepOnce(); break;
    case WM_LBUTTONDOWN:
        if (y >= 820 && y <= 852) {
            if (x >= 30 && x < 118) app.playing = !app.finished;
            else if (x >= 130 && x < 218) app.playing = false;
            else if (x >= 230 && x < 318) { app.playing = false; stepOnce(); }
            else if (x >= 400 && x <= 620) { app.dragging = true; SetCapture(h); setSpeed(h, x); }
        }
        break;
    case WM_MOUSEMOVE: if (!app.dragging) return 0; setSpeed(h, x); break;
    case WM_LBUTTONUP: app.dragging = false; ReleaseCapture(); return 0;
    case WM_MOUSEWHEEL: {
        POINT p = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) }; ScreenToClient(h, &p);
        (p.x / sx < 635 ? app.invScroll : app.histScroll) += GET_WHEEL_DELTA_WPARAM(wp) > 0 ? -1 : 1;
        break;
    }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    default: return DefWindowProcW(h, m, wp, lp);
    }
    InvalidateRect(h, nullptr, FALSE);
    return 0;
}

int main(int argc, char* argv[]) {
    char path[MAX_PATH] = "";
    if (argc > 1) snprintf(path, MAX_PATH, "%s", argv[1]);
    else {
        OPENFILENAMEA o = {}; o.lStructSize = sizeof(o);
        o.lpstrFilter = "Input files (*.txt)\0*.txt\0"; o.lpstrFile = path; o.nMaxFile = MAX_PATH;
        o.lpstrInitialDir = "inputs"; o.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
        if (!GetOpenFileNameA(&o)) return 0;
    }
    // outputs/<name with "input" replaced by "output">
    std::string name = path;
    size_t slash = name.find_last_of("/\\");
    if (slash != std::string::npos) name = name.substr(slash + 1);
    size_t at = name.find("input");
    if (at != std::string::npos) name.replace(at, 5, "output"); else name = "output_" + name;
    static std::string outputName = "outputs/" + name;

    // Switch mode: "program input switch [threshold]", or answer the question.
    bool switching = argc > 2 && std::string(argv[2]) == "switch";
    if (argc <= 1)
        switching = MessageBoxA(nullptr, "Run in Switch mode (smart lane switching)?\nThe input file needs a distance table.",
                                "Supermarket Rush", MB_YESNO | MB_ICONQUESTION) == IDYES;

    DistanceTable<int> distances;
    Config config; Array<Counter*> counters; Array<Loader::InitialProduct> initial; EventList events;
    if (!Loader::loadInputFile(path, config, counters, initial, events, switching ? &distances : nullptr)) {
        for (int i = 0; i < counters.size(); ++i) delete counters[i];
        MessageBoxA(nullptr, "Could not load the input file (see the console).", "Supermarket Rush", MB_ICONERROR);
        return 1;
    }
    ProductCatalogue<StoreProduct> catalogue;
    for (int i = 0; i < initial.size(); ++i) {
        const Loader::InitialProduct& p = initial[i];
        const char* reason = "";
        if (!catalogue.addProduct(p.id, p.name, p.category, p.price, p.stock, reason))
            fprintf(stderr, "Skipped product %d: %s\n", p.id, reason);
    }
    StoreInventory inventory(catalogue);
    OperationsLog<StoreProduct> log;
    CatalogueOperations<StoreProduct> operations(catalogue, log);
    Sorter<StoreProduct> sorter;
    TransactionManager transactions(inventory, log);
    CustomerRegistry customers;
    CheckoutQueues queues(counters.isEmpty() ? nullptr : &counters[0], counters.size(), config);
    SimContext context{ customers, queues, catalogue, operations, sorter, transactions };
    Simulator simulator(config, counters, events, queues, inventory, transactions, context);

    if (switching)
        simulator.enableSwitching(distances, argc > 3 ? atoi(argv[3]) : config.getAutoEscalateAfter() / 2);
    app.sim = &simulator; app.counters = &counters; app.queues = &queues;
    app.inventory = &inventory; app.transactions = &transactions;
    auto write = [&]() {
        bool ok = OutputWriter::writeOutputFile(outputName, customers, counters, queues, catalogue,
                                                inventory, transactions, log, sorter);
        if (ok && simulator.isSwitching())
            std::ofstream(outputName.c_str(), std::ios::app)
                << "Lane switches: " << simulator.getSwitchCount() << ", Walking time: " << simulator.getWalkingTotal()
                << " (threshold " << simulator.getThreshold() << ")\n";
        return ok;
    };
    static decltype(write)* writer; writer = &write; app.context = writer;
    app.writeOutput = [](App& a) { a.written = (*static_cast<decltype(write)*>(a.context))(); };
    stepOnce();   // show timestep 0

    SetProcessDPIAware();
    GdiplusStartupInput in; ULONG_PTR token; GdiplusStartup(&token, &in, nullptr);
    WNDCLASSW wc = {}; wc.lpfnWndProc = proc; wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW); wc.lpszClassName = L"SupermarketRush";
    RegisterClassW(&wc);
    RECT work; SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    float scale = (work.bottom - work.top - 60) / (float)H;   // fit the screen height
    if (scale > 1.5f) scale = 1.5f;
    RECT r = { 0, 0, (LONG)(W * scale), (LONG)(H * scale) };
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    HWND h = CreateWindowW(wc.lpszClassName, L"Supermarket Rush - Team 16", WS_OVERLAPPEDWINDOW,
                           CW_USEDEFAULT, 0, r.right - r.left, r.bottom - r.top, nullptr, nullptr, wc.hInstance, nullptr);
    ShowWindow(h, SW_SHOW); setTimer(h);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }

    // Closed early: finish the run so the output file is the same as the console version.
    while (!app.finished) stepOnce();
    GdiplusShutdown(token);
    Cleanup::releaseAll(counters, events, transactions, customers, inventory);
    return app.written ? 0 : 1;
}
