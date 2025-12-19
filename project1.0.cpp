#include <windows.h>
#include <vector>
#include <ctime>
#include <sstream>
#include <cstring>
#include <cstdlib>

// ================= Parking Slot Structure =================
struct ParkingSlot {
    int slotNumber;
    bool isOccupied;
    char vehicleNumber[50];
    char vehicleType[50];
    char ownerName[50];
    char ownerCNIC[20];
    char ownerPhone[20];
    time_t entryTime;
};

// ================= Global Variables =================
std::vector<ParkingSlot> parkingSlots(20);
int totalSlots = 20;
int occupiedSlots = 0;
double hourlyRate = 50.0;

HWND hSlotDisplay, hVehicleNum, hVehicleType, hSlotNum;
HWND hOwnerName, hOwnerCNIC, hOwnerPhone;
HWND hBtnParkIn, hBtnParkOut, hBtnRefresh;
HWND hOccupancyLabel;

HBRUSH hBgBrush;

// ================= Function Declarations =================
void InitializeParkingSlots();
void UpdateDisplay();
void ParkVehicle(HWND hwnd);
void RemoveVehicle(HWND hwnd);
double CalculateFee(time_t entryTime);

// ================= Window Procedure =================
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch(msg)
    {
        case WM_CREATE:
            InitializeParkingSlots();
            hBgBrush = CreateSolidBrush(RGB(240,248,255));
            break;

        case WM_CTLCOLORSTATIC:
        {
            HDC hdc = (HDC)wParam;
            SetBkColor(hdc, RGB(240,248,255));
            return (LRESULT)hBgBrush;
        }

        case WM_COMMAND:
            if ((HWND)lParam == hBtnParkIn) ParkVehicle(hwnd);
            else if ((HWND)lParam == hBtnParkOut) RemoveVehicle(hwnd);
            else if ((HWND)lParam == hBtnRefresh) UpdateDisplay();
            break;

        case WM_DESTROY:
            DeleteObject(hBgBrush);
            PostQuitMessage(0);
            break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// ================= Initialize Slots =================
void InitializeParkingSlots()
{
    for (int i = 0; i < totalSlots; i++)
    {
        parkingSlots[i].slotNumber = i + 1;
        parkingSlots[i].isOccupied = false;
        parkingSlots[i].vehicleNumber[0] = '\0';
        parkingSlots[i].vehicleType[0] = '\0';
        parkingSlots[i].ownerName[0] = '\0';
        parkingSlots[i].ownerCNIC[0] = '\0';
        parkingSlots[i].ownerPhone[0] = '\0';
        parkingSlots[i].entryTime = 0;
    }
}

// ================= Update Display =================
void UpdateDisplay()
{
    std::ostringstream oss;
    oss << "=== PARKING SLOTS STATUS ===\r\n\r\n";

    for (int i = 0; i < totalSlots; i++)
    {
        oss << "Slot " << parkingSlots[i].slotNumber << ": ";
        if (parkingSlots[i].isOccupied)
        {
            oss << "[OCCUPIED]\r\n";
            oss << "  Vehicle: " << parkingSlots[i].vehicleNumber << "\r\n";
            oss << "  Type: " << parkingSlots[i].vehicleType << "\r\n";
            oss << "  Owner: " << parkingSlots[i].ownerName << "\r\n";
            oss << "  CNIC: " << parkingSlots[i].ownerCNIC << "\r\n";
            oss << "  Phone: " << parkingSlots[i].ownerPhone << "\r\n";
        }
        else
            oss << "[AVAILABLE]\r\n";

        oss << "\r\n";
    }

    SetWindowTextA(hSlotDisplay, oss.str().c_str());

    char occ[100];
    sprintf(occ, "Occupied: %d / %d | Available: %d",
            occupiedSlots, totalSlots, totalSlots - occupiedSlots);
    SetWindowTextA(hOccupancyLabel, occ);
}

// ================= Park Vehicle =================
void ParkVehicle(HWND hwnd)
{
    char slotStr[10], vNum[50], vType[50];
    char oName[50], oCNIC[20], oPhone[20];

    GetWindowTextA(hVehicleNum, vNum, 50);
    GetWindowTextA(hVehicleType, vType, 50);
    GetWindowTextA(hOwnerName, oName, 50);
    GetWindowTextA(hOwnerCNIC, oCNIC, 20);
    GetWindowTextA(hOwnerPhone, oPhone, 20);
    GetWindowTextA(hSlotNum, slotStr, 10);

    if (strlen(vNum)==0 || strlen(vType)==0 || strlen(oName)==0 ||
        strlen(oCNIC)==0 || strlen(oPhone)==0 || strlen(slotStr)==0)
    {
        MessageBoxA(hwnd, "Fill all fields!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    int slot = atoi(slotStr) - 1;
    if (slot < 0 || slot >= totalSlots || parkingSlots[slot].isOccupied)
    {
        MessageBoxA(hwnd, "Invalid or occupied slot!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    parkingSlots[slot].isOccupied = true;
    strcpy(parkingSlots[slot].vehicleNumber, vNum);
    strcpy(parkingSlots[slot].vehicleType, vType);
    strcpy(parkingSlots[slot].ownerName, oName);
    strcpy(parkingSlots[slot].ownerCNIC, oCNIC);
    strcpy(parkingSlots[slot].ownerPhone, oPhone);
    parkingSlots[slot].entryTime = time(0);

    occupiedSlots++;

    MessageBoxA(hwnd, "Vehicle parked successfully!", "Success", MB_OK);

    SetWindowTextA(hVehicleNum, "");
    SetWindowTextA(hVehicleType, "");
    SetWindowTextA(hOwnerName, "");
    SetWindowTextA(hOwnerCNIC, "");
    SetWindowTextA(hOwnerPhone, "");
    SetWindowTextA(hSlotNum, "");

    UpdateDisplay();
}

// ================= Remove Vehicle =================
void RemoveVehicle(HWND hwnd)
{
    char slotStr[10];
    GetWindowTextA(hSlotNum, slotStr, 10);

    if (strlen(slotStr) == 0)
    {
        MessageBoxA(hwnd, "Enter slot number!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    int slot = atoi(slotStr) - 1;
    if (slot < 0 || slot >= totalSlots || !parkingSlots[slot].isOccupied)
    {
        MessageBoxA(hwnd, "Invalid or empty slot!", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    double fee = CalculateFee(parkingSlots[slot].entryTime);

    char msg[300];
    sprintf(msg,
        "Owner: %s\nCNIC: %s\nPhone: %s\nVehicle: %s\nFee: Rs. %.2f",
        parkingSlots[slot].ownerName,
        parkingSlots[slot].ownerCNIC,
        parkingSlots[slot].ownerPhone,
        parkingSlots[slot].vehicleNumber,
        fee);

    MessageBoxA(hwnd, msg, "Parking Receipt", MB_OK | MB_ICONINFORMATION);

    parkingSlots[slot].isOccupied = false;
    occupiedSlots--;

    UpdateDisplay();
}

// ================= Calculate Fee =================
double CalculateFee(time_t entryTime)
{
    double hours = difftime(time(0), entryTime) / 3600.0;
    if (hours < 1) hours = 1;
    return hours * hourlyRate;
}

// ================= WinMain =================
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow)
{
    const char CLASS_NAME[] = "SmartParking";

    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(240,248,255));
    RegisterClassEx(&wc);

    HWND hwnd = CreateWindow(CLASS_NAME,
        "Smart Car Parking System",
        WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT, 950, 720,
        NULL, NULL, hInst, NULL);

    int y = 60;

    CreateWindow("STATIC","Vehicle Number:",WS_CHILD|WS_VISIBLE,20,y,150,25,hwnd,NULL,hInst,NULL);
    hVehicleNum = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,170,y,200,25,hwnd,NULL,hInst,NULL);
    y+=40;

    CreateWindow("STATIC","Vehicle Type:",WS_CHILD|WS_VISIBLE,20,y,150,25,hwnd,NULL,hInst,NULL);
    hVehicleType = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,170,y,200,25,hwnd,NULL,hInst,NULL);
    y+=40;

    CreateWindow("STATIC","Owner Name:",WS_CHILD|WS_VISIBLE,20,y,150,25,hwnd,NULL,hInst,NULL);
    hOwnerName = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,170,y,200,25,hwnd,NULL,hInst,NULL);
    y+=40;

    CreateWindow("STATIC","Owner CNIC:",WS_CHILD|WS_VISIBLE,20,y,150,25,hwnd,NULL,hInst,NULL);
    hOwnerCNIC = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,170,y,200,25,hwnd,NULL,hInst,NULL);
    y+=40;

    CreateWindow("STATIC","Phone Number:",WS_CHILD|WS_VISIBLE,20,y,150,25,hwnd,NULL,hInst,NULL);
    hOwnerPhone = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,170,y,200,25,hwnd,NULL,hInst,NULL);
    y+=40;

    CreateWindow("STATIC","Slot Number:",WS_CHILD|WS_VISIBLE,20,y,150,25,hwnd,NULL,hInst,NULL);
    hSlotNum = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,170,y,200,25,hwnd,NULL,hInst,NULL);

    hBtnParkIn = CreateWindow("BUTTON","Park In",WS_CHILD|WS_VISIBLE,20,y+40,100,35,hwnd,NULL,hInst,NULL);
    hBtnParkOut = CreateWindow("BUTTON","Park Out",WS_CHILD|WS_VISIBLE,130,y+40,100,35,hwnd,NULL,hInst,NULL);
    hBtnRefresh = CreateWindow("BUTTON","Refresh",WS_CHILD|WS_VISIBLE,240,y+40,100,35,hwnd,NULL,hInst,NULL);

    hOccupancyLabel = CreateWindow("STATIC","",WS_CHILD|WS_VISIBLE,20,y+85,400,25,hwnd,NULL,hInst,NULL);

    hSlotDisplay = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER|
        ES_MULTILINE|ES_READONLY|WS_VSCROLL,
        20,y+120,900,350,hwnd,NULL,hInst,NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateDisplay();

    MSG msg;
    while (GetMessage(&msg,NULL,0,0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
