#include "RouteNavigator.h"
class CSaveDataFile {
public:
    UINT_PTR ReadByte(uint8_t* pDst, DWORD dwMinVer);
    UINT_PTR WriteByte(const uint8_t* pSrc, DWORD dwMinVer);
};

// External helpers
CTown* GetTownByID(int eTown);                                       // 0x1400a8330
int MakeLocatorKey(int nKind, int nId);                              // 0x14013fb70
class CLocator;
CLocator* GetLocatorByKey(int nLocatorId);                           // 0x14013fcc0
struct SPoint2D { int x; int y; };
SPoint2D GetCrustAbsDelta(const SPoint2D& rA, const SPoint2D& rB);   // 0x14013f8e0
unsigned int IntSqrtScaled(unsigned int dwVal, unsigned int dwScale); // 0x140140e10


// Local helper declarations
ERoute& operator++(ERoute& rVal);                                    // 0x1401f4fe0
ERouteLocator& operator++(ERouteLocator& rVal);                      // 0x1401f5010
inline ETown& operator++(ETown& rVal);                                      // 0x1401f5040
ETown ExtractLocatorID(int nLocatorId);                              // 0x1401f49f0
uint8_t RouteToByte(const ERoute& rVal);                             // 0x1401f5ca0
uint8_t LocatorToByte(const ERouteLocator& rVal);                    // 0x1401f5ce0
inline uint8_t TownToByte(const ETown& rVal);                               // 0x1401f5ee0
int SearchTownRoute(ETown eStart, ETown eDest, SRouteByte* pabyOut, int nMaxCount, EForce eForce); // 0x1401f3b10

// GLOBAL: DK4HD 0x14429d090
SRoute g_RouteArrays[NUM_ROUTE];

// GLOBAL: DK4HD 0x14429e670
CTownRoute g_TownRoute;

struct SRouteInit {
    uint8_t m_byTownA;
    uint8_t m_byTownB;
    uint8_t m_byJunc0;
    uint8_t m_byJunc1;
    uint8_t m_byJunc2;
    uint8_t m_byJunc3;
};
static_assert(sizeof(SRouteInit) == 6, "SRouteInit size must be 6");

// GLOBAL: DK4HD 0x1406893d0
static SRouteInit s_abyRouteTable[200] = {
    { 0x00, 0x01, 0x03, 0x81, 0x82, 0x00 },
    { 0x00, 0x02, 0x04, 0x05, 0x61, 0xA5 },
    { 0x00, 0x03, 0x03, 0xA5, 0xA5, 0xA5 },
    { 0x00, 0x05, 0x04, 0x83, 0xA5, 0xA5 },
    { 0x01, 0x04, 0x00, 0x82, 0x02, 0xA5 },
    { 0x02, 0x03, 0x61, 0x05, 0x04, 0xA5 },
    { 0x02, 0x05, 0x61, 0x05, 0x83, 0xA5 },
    { 0x03, 0x04, 0x03, 0x81, 0x01, 0x02 },
    { 0x04, 0x0B, 0x5A, 0x5B, 0xA5, 0xA5 },
    { 0x05, 0x08, 0x06, 0x07, 0xA5, 0xA5 },
    { 0x06, 0x07, 0x0A, 0x0C, 0x0D, 0xA5 },
    { 0x06, 0x08, 0x09, 0x08, 0xA5, 0xA5 },
    { 0x06, 0x09, 0x0A, 0xA5, 0xA5, 0xA5 },
    { 0x07, 0x09, 0x0D, 0xA5, 0xA5, 0xA5 },
    { 0x07, 0x0A, 0x0E, 0x85, 0xA5, 0xA5 },
    { 0x08, 0x09, 0x84, 0x0B, 0xA5, 0xA5 },
    { 0x0B, 0x0C, 0x86, 0x0F, 0x10, 0xA5 },
    { 0x0B, 0x0D, 0x86, 0x0F, 0xA5, 0xA5 },
    { 0x1F, 0x3F, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x0C, 0x0D, 0x10, 0xA5, 0xA5, 0xA5 },
    { 0x0C, 0x0E, 0x11, 0x12, 0xA5, 0xA5 },
    { 0x0C, 0x1B, 0x11, 0xA5, 0xA5, 0xA5 },
    { 0x0D, 0x0E, 0x10, 0x11, 0x12, 0xA5 },
    { 0x0D, 0x1F, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x0E, 0x10, 0x12, 0x13, 0xA5, 0xA5 },
    { 0x0E, 0x1B, 0x12, 0x11, 0xA5, 0xA5 },
    { 0x0F, 0x10, 0x14, 0xA5, 0xA5, 0xA5 },
    { 0x0F, 0x11, 0x15, 0x19, 0xA5, 0xA5 },
    { 0x0F, 0x1B, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x11, 0x13, 0x1C, 0x1D, 0xA5, 0xA5 },
    { 0x11, 0x17, 0x19, 0x1A, 0xA5, 0xA5 },
    { 0x11, 0x1A, 0x19, 0xA5, 0xA5, 0xA5 },
    { 0x11, 0x1C, 0x19, 0x18, 0x17, 0xA5 },
    { 0x12, 0x17, 0x1B, 0xA5, 0xA5, 0xA5 },
    { 0x13, 0x14, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x13, 0x16, 0x1D, 0x62, 0x1E, 0xA5 },
    { 0x13, 0x17, 0x1D, 0x1C, 0x1A, 0xA5 },
    { 0x14, 0x15, 0x1F, 0x20, 0xA5, 0xA5 },
    { 0x14, 0x16, 0x1E, 0xA5, 0xA5, 0xA5 },
    { 0x14, 0x19, 0x1F, 0xA5, 0xA5, 0xA5 },
    { 0x14, 0x1A, 0x1D, 0xA5, 0xA5, 0xA5 },
    { 0x15, 0x18, 0x20, 0x23, 0xA5, 0xA5 },
    { 0x15, 0x19, 0x20, 0x21, 0xA5, 0xA5 },
    { 0x18, 0x19, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x19, 0x1A, 0x22, 0xA5, 0xA5, 0xA5 },
    { 0x1A, 0x1C, 0x17, 0xA5, 0xA5, 0xA5 },
    { 0x1B, 0x1C, 0x63, 0x16, 0xA5, 0xA5 },
    { 0x1D, 0x48, 0x27, 0x26, 0x6C, 0xA5 },
    { 0x1D, 0x21, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x1E, 0x1F, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x1F, 0x20, 0x64, 0x24, 0xA5, 0xA5 },
    { 0x21, 0x23, 0x28, 0x65, 0xA5, 0xA5 },
    { 0x22, 0x23, 0x87, 0x2A, 0x29, 0xA5 },
    { 0x22, 0x24, 0x66, 0x2B, 0xA5, 0xA5 },
    { 0x24, 0x25, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x25, 0x27, 0x67, 0x5C, 0x5D, 0xA5 },
    { 0x26, 0x29, 0x88, 0x2F, 0xA5, 0xA5 },
    { 0x27, 0x28, 0x2C, 0x2D, 0x68, 0xA5 },
    { 0x28, 0x29, 0x2E, 0xA5, 0xA5, 0xA5 },
    { 0x28, 0x2B, 0x68, 0xA5, 0xA5, 0xA5 },
    { 0x2A, 0x2B, 0x30, 0xA5, 0xA5, 0xA5 },
    { 0x2A, 0x2C, 0x31, 0xA5, 0xA5, 0xA5 },
    { 0x2A, 0x4E, 0x31, 0x32, 0x35, 0xA5 },
    { 0x2C, 0x2D, 0x33, 0x34, 0xA5, 0xA5 },
    { 0x2D, 0x2E, 0x36, 0xA5, 0xA5, 0xA5 },
    { 0x2E, 0x2F, 0x5E, 0x5F, 0xA5, 0xA5 },
    { 0x2F, 0x30, 0x37, 0x38, 0x39, 0xA5 },
    { 0x2F, 0x33, 0x37, 0x38, 0xA5, 0xA5 },
    { 0x30, 0x31, 0x41, 0xA5, 0xA5, 0xA5 },
    { 0x30, 0x32, 0x39, 0x3A, 0xA5, 0xA5 },
    { 0x31, 0x34, 0x41, 0x40, 0x3F, 0xA5 },
    { 0x31, 0x38, 0x60, 0xA5, 0xA5, 0xA5 },
    { 0x32, 0x33, 0x3B, 0x8A, 0xA5, 0xA5 },
    { 0x32, 0x51, 0x3A, 0xA5, 0xA5, 0xA5 },
    { 0x34, 0x35, 0x8B, 0x3E, 0xA5, 0xA5 },
    { 0x36, 0x37, 0x8C, 0x8D, 0x44, 0xA5 },
    { 0x36, 0x39, 0x45, 0x46, 0xA5, 0xA5 },
    { 0x36, 0x3C, 0x8C, 0x8D, 0xA5, 0xA5 },
    { 0x37, 0x38, 0x43, 0x42, 0xA5, 0xA5 },
    { 0x37, 0x3C, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x39, 0x3A, 0x46, 0x8E, 0xA5, 0xA5 },
    { 0x39, 0x3B, 0x46, 0x47, 0x48, 0x49 },
    { 0x3A, 0x3B, 0x4A, 0x4B, 0x95, 0x4C },
    { 0x3A, 0x3C, 0x69, 0x6A, 0xA5, 0xA5 },
    { 0x3D, 0x40, 0x50, 0x51, 0x52, 0xA5 },
    { 0x3D, 0x41, 0x50, 0x4E, 0xA5, 0xA5 },
    { 0x3D, 0x42, 0x50, 0xA5, 0xA5, 0xA5 },
    { 0x3E, 0x3F, 0x55, 0x90, 0x56, 0xA5 },
    { 0x3E, 0x40, 0x54, 0x53, 0xA5, 0xA5 },
    { 0x3E, 0x44, 0x91, 0xA5, 0xA5, 0xA5 },
    { 0x3F, 0x44, 0x56, 0x90, 0x55, 0x91 },
    { 0x41, 0x42, 0x4D, 0xA5, 0xA5, 0xA5 },
    { 0x44, 0x47, 0x91, 0x92, 0x58, 0xA5 },
    { 0x2A, 0x4C, 0x99, 0xA5, 0xA5, 0xA5 },
    { 0x40, 0x42, 0x52, 0x8F, 0x4F, 0xA5 },
    { 0x0B, 0x1E, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x10, 0x1C, 0x80, 0x16, 0xA5, 0xA5 },
    { 0x40, 0x44, 0x57, 0x91, 0xA5, 0xA5 },
    { 0x1E, 0x3F, 0x96, 0xA5, 0xA5, 0xA5 },
    { 0x3B, 0x3C, 0x49, 0x48, 0x6A, 0xA5 },
    { 0x20, 0x45, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x02, 0x08, 0x61, 0x05, 0x07, 0xA5 },
    { 0x30, 0x33, 0x39, 0x38, 0xA5, 0xA5 },
    { 0x09, 0x0A, 0x0C, 0x0D, 0x0E, 0x85 },
    { 0x01, 0x03, 0x00, 0x82, 0x81, 0x03 },
    { 0x11, 0x14, 0x1C, 0x1D, 0xA5, 0xA5 },
    { 0x20, 0x47, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x20, 0x48, 0x25, 0xA5, 0xA5, 0xA5 },
    { 0x1D, 0x49, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x21, 0x49, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x22, 0x4A, 0x66, 0x6D, 0xA5, 0xA5 },
    { 0x24, 0x4A, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x25, 0x4A, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x24, 0x4B, 0x6E, 0xA5, 0xA5, 0xA5 },
    { 0x25, 0x4B, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x4A, 0x4B, 0x6D, 0xA5, 0xA5, 0xA5 },
    { 0x25, 0x4C, 0x67, 0x6F, 0x70, 0xA5 },
    { 0x27, 0x4C, 0x2C, 0x70, 0xA5, 0xA5 },
    { 0x28, 0x4C, 0x68, 0x2D, 0xA5, 0xA5 },
    { 0x28, 0x4D, 0x71, 0xA5, 0xA5, 0xA5 },
    { 0x2B, 0x4D, 0x72, 0xA5, 0xA5, 0xA5 },
    { 0x2C, 0x4E, 0x32, 0x35, 0xA5, 0xA5 },
    { 0x2C, 0x50, 0x33, 0x34, 0x5E, 0xA5 },
    { 0x2D, 0x4F, 0x73, 0xA5, 0xA5, 0xA5 },
    { 0x4E, 0x4F, 0x89, 0xA5, 0xA5, 0xA5 },
    { 0x4E, 0x50, 0x74, 0xA5, 0xA5, 0xA5 },
    { 0x4F, 0x50, 0x74, 0xA5, 0xA5, 0xA5 },
    { 0x2D, 0x50, 0x74, 0xA5, 0xA5, 0xA5 },
    { 0x2E, 0x50, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x2F, 0x50, 0x5F, 0x5E, 0xA5, 0xA5 },
    { 0x2F, 0x51, 0x37, 0x38, 0x3A, 0xA5 },
    { 0x33, 0x51, 0x38, 0x3A, 0xA5, 0xA5 },
    { 0x30, 0x51, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x31, 0x51, 0x75, 0xA5, 0xA5, 0xA5 },
    { 0x38, 0x51, 0x75, 0xA5, 0xA5, 0xA5 },
    { 0x32, 0x52, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x32, 0x53, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x32, 0x54, 0x3C, 0x77, 0x76, 0xA5 },
    { 0x33, 0x52, 0x8A, 0x3B, 0x78, 0xA5 },
    { 0x33, 0x54, 0x8A, 0x3B, 0x77, 0x76 },
    { 0x35, 0x53, 0x3D, 0x7A, 0x79, 0xA5 },
    { 0x35, 0x54, 0x3D, 0x76, 0xA5, 0xA5 },
    { 0x2F, 0x52, 0x37, 0x38, 0x78, 0xA5 },
    { 0x52, 0x53, 0x7B, 0xA5, 0xA5, 0xA5 },
    { 0x52, 0x54, 0x76, 0xA5, 0xA5, 0xA5 },
    { 0x53, 0x54, 0x77, 0x76, 0xA5, 0xA5 },
    { 0x36, 0x55, 0x45, 0x7C, 0xA5, 0xA5 },
    { 0x39, 0x55, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x3A, 0x55, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x3C, 0x55, 0x7C, 0xA5, 0xA5, 0xA5 },
    { 0x36, 0x3A, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x31, 0x37, 0x60, 0x43, 0xA5, 0xA5 },
    { 0x45, 0x47, 0x93, 0x59, 0x94, 0xA5 },
    { 0x3D, 0x46, 0x50, 0xA5, 0xA5, 0xA5 },
    { 0x40, 0x46, 0x52, 0xA5, 0xA5, 0xA5 },
    { 0x42, 0x46, 0x4F, 0x7D, 0xA5, 0xA5 },
    { 0x3E, 0x43, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x3F, 0x43, 0x56, 0x90, 0x55, 0xA5 },
    { 0x40, 0x43, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x43, 0x44, 0x7F, 0x57, 0x91, 0xA5 },
    { 0x43, 0x46, 0x7E, 0xA5, 0xA5, 0xA5 },
    { 0x01, 0x3D, 0x00, 0x97, 0x98, 0xA5 },
    { 0x05, 0x03, 0x06, 0x04, 0xA5, 0xA5 },
    { 0x03, 0x08, 0x04, 0x07, 0xA5, 0xA5 },
    { 0x0C, 0x1E, 0x10, 0xA5, 0xA5, 0xA5 },
    { 0x5C, 0x19, 0x22, 0xA5, 0xA5, 0xA5 },
    { 0x39, 0x3C, 0x46, 0x6A, 0xA5, 0xA5 },
    { 0x0F, 0x1C, 0x6B, 0x16, 0xA5, 0xA5 },
    { 0x13, 0x19, 0x1D, 0x1F, 0xA5, 0xA5 },
    { 0x13, 0x1A, 0x1D, 0xA5, 0xA5, 0xA5 },
    { 0x57, 0x16, 0x9A, 0xA5, 0xA5, 0xA5 },
    { 0x56, 0x3D, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x58, 0x02, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x59, 0x37, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x59, 0x38, 0x43, 0x42, 0xA5, 0xA5 },
    { 0x56, 0x42, 0x4E, 0xA5, 0xA5, 0xA5 },
    { 0x58, 0x05, 0x61, 0x05, 0x83, 0xA5 },
    { 0x5A, 0x00, 0x9B, 0x81, 0x03, 0xA5 },
    { 0x5A, 0x03, 0x9B, 0x81, 0x03, 0xA5 },
    { 0x5A, 0x01, 0x01, 0x82, 0x00, 0xA5 },
    { 0x5A, 0x04, 0x01, 0x02, 0xA5, 0xA5 },
    { 0x5C, 0x1A, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x5C, 0x11, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x5C, 0x14, 0x1C, 0x1D, 0xA5, 0xA5 },
    { 0x5C, 0x13, 0x1C, 0x1D, 0xA5, 0xA5 },
    { 0x0F, 0x5B, 0x6B, 0xA5, 0xA5, 0xA5 },
    { 0x5B, 0x11, 0x15, 0x19, 0xA5, 0xA5 },
    { 0x5B, 0x1C, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x5D, 0x34, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x5D, 0x53, 0x9F, 0xA1, 0xA5, 0xA5 },
    { 0x5D, 0x30, 0x3F, 0xA2, 0xA5, 0xA5 },
    { 0x5E, 0x39, 0xA0, 0x8E, 0x46, 0xA5 },
    { 0x5E, 0x3A, 0xA5, 0xA5, 0xA5, 0xA5 },
    { 0x5E, 0x36, 0x69, 0x45, 0xA5, 0xA5 },
    { 0x5F, 0x3B, 0x9E, 0x9D, 0x9C, 0xA5 },
    { 0x60, 0x44, 0x92, 0x91, 0xA5, 0xA5 },
    { 0x60, 0x47, 0x92, 0xA3, 0x58, 0xA5 },
    { 0x60, 0x3E, 0x92, 0xA5, 0xA5, 0xA5 },
    { 0x60, 0x3F, 0x92, 0x55, 0x90, 0x56 },
    { 0x5D, 0x31, 0x3F, 0x40, 0x41, 0xA5 },
};

// FUNCTION: DK4HD 0x1401f34f0
SRoute::SRoute()
{
}

// FUNCTION: DK4HD 0x1401f3500
CRouteNavigator::CRouteNavigator()
{
    m_byRoute.m_byVal = INVALID_ROUTE;
}

// FUNCTION: DK4HD 0x1401f3530
CTownNavigator::CTownNavigator()
    : CRouteNavigator()
    , m_byStartTown{ INVALID_TOWN }
    , m_byDestTown{ INVALID_TOWN }
{
}

// FUNCTION: DK4HD 0x1401f35b0
CTownRoute::CTownRoute()
{
    m_bInitialized = FALSE;
}

// FUNCTION: DK4HD 0x1401f35f0
SRouteArray::SRouteArray() noexcept
{
}

// FUNCTION: DK4HD 0x1401f3620
STownAccess::STownAccess() noexcept
    : SRouteArray()
{
}

// FUNCTION: DK4HD 0x1401f3680
CRouteNavigator::~CRouteNavigator()
{
}

// FUNCTION: DK4HD 0x1401f36a0
CTownNavigator::~CTownNavigator()
{
}

// FUNCTION: DK4HD 0x1401f36f0
CTownRoute::~CTownRoute()
{
}

// FUNCTION: DK4HD 0x1401f3860
void STownNeighbor::Add(ETown eTown)
{
    if (!Contains(eTown)) {
        m_aData[GetCount()].m_byVal = TownToByte(eTown);
        m_aData[8].m_byVal++;
    }
}

// FUNCTION: DK4HD 0x1401f3910
BOOL CTownNavigator::AdvanceRoute()
{
    SRouteArray* pArr = GetRouteArray();
    ERoute eNext = INVALID_ROUTE;
    if (m_byStartTown.m_byVal <= m_byDestTown.m_byVal) {
        eNext = pArr->GetNextRoute(m_byRoute.Get());
    } else {
        eNext = pArr->GetPrevRoute(m_byRoute.Get());
    }

    if (eNext != INVALID_ROUTE) {
        return SetRoute(eNext, CRouteNavigator::GetDestTown());
    } else {
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x1401f3a10
BOOL CRouteNavigator::AdvanceLocator()
{
    SRoute* pRoute = GetRoute(m_byRoute.Get());
    m_byCurLocator.m_byVal = m_byNextLocator.m_byVal;
    m_byNextLocator.m_byVal = LocatorToByte(pRoute->GetNextLocator(m_byNextLocator.Get(), m_byEndLocator.Get()));
    return m_byNextLocator.m_byVal != INVALID_ROUTELOCATOR;
}

struct SRouteConnect {
    ERoute eRoute;    // +0x00
    ETown  ePrevTown; // +0x04
    int    nStep;     // +0x08
    DWORD  dwDist;    // +0x0C
};
static_assert(sizeof(SRouteConnect) == 0x10, "SRouteConnect size must be 0x10");

// FUNCTION: DK4HD 0x1401f3b10
int SearchTownRoute(ETown eStart, ETown eDest, SRouteByte* pabyOut, int nMaxCount, EForce eForce)
{
    SRouteConnect asConnect[NUM_TOWN];
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        asConnect[eTown].eRoute = INVALID_ROUTE;
        asConnect[eTown].ePrevTown = INVALID_TOWN;
        asConnect[eTown].nStep = nMaxCount + 1;
        asConnect[eTown].dwDist = 0xFFFFFFFF;
    }

    asConnect[eDest].nStep = 0;
    asConnect[eDest].dwDist = 0;

    BOOL bUpdated = TRUE;
    for (int nStep = 0; bUpdated && nStep < nMaxCount; ++nStep) {
        bUpdated = FALSE;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (asConnect[eTown].nStep == nStep) {
                for (ERoute eRoute = ROUTE_MIN; eRoute < NUM_ROUTE; ++eRoute) {
                    if (eForce != INVALID_FORCE && !g_RouteArrays[eRoute].HasForceShareBoth(eForce)) {
                        continue;
                    }
                    SRoute* pRoute = GetRoute(eRoute);
                    ETown eOther = pRoute->GetOtherTown(eTown);
                    if (eOther != INVALID_TOWN) {
                        DWORD dwDist = asConnect[eTown].dwDist + pRoute->GetDist();
                        if (dwDist < asConnect[eOther].dwDist) {
                            asConnect[eOther].eRoute = eRoute;
                            asConnect[eOther].ePrevTown = eTown;
                            asConnect[eOther].nStep = asConnect[eTown].nStep + 1;
                            asConnect[eOther].dwDist = dwDist;
                            bUpdated = TRUE;
                        }
                    }
                }
            }
        }
    }

    if (asConnect[eStart].nStep <= nMaxCount) {
        ETown eCur = eStart;
        int nCount = asConnect[eStart].nStep;
        for (int i = 0; i < nCount; ++i) {
            pabyOut[i].m_byVal = RouteToByte(asConnect[eCur].eRoute);
            eCur = asConnect[eCur].ePrevTown;
        }
        return nCount;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401f3fe0
BOOL SRoute::IsPlayerShareBoth() const
{
    return GetTownByID(GetTownA())->GetPlayerShare() > 0 && GetTownByID(GetTownB())->GetPlayerShare() > 0;
}

// FUNCTION: DK4HD 0x1401f4080
BOOL SRoute::HasForceShareBoth(EForce eForce) const
{
    return GetTownByID(GetTownA())->GetShare(eForce) > 0 && GetTownByID(GetTownB())->GetShare(eForce) > 0;
}

// FUNCTION: DK4HD 0x1401f4120
BOOL CRouteNavigator::SetDirectTown(ETown eStartTown, ETown eDestTown)
{
    Reset();
    for (ERoute eRoute = ROUTE_MIN; eRoute < NUM_ROUTE; ++eRoute) {
        if (g_RouteArrays[eRoute].GetOtherTown(eStartTown) == eDestTown) {
            return SetRoute(eRoute, eStartTown);
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f4200
BOOL CTownNavigator::Search(ETown eStartTown, ETown eDestTown, EForce eForce)
{
    ETown eTown1 = eStartTown;
    ETown eTown2 = eDestTown;
    if (eDestTown < eStartTown) {
        eTown1 = eDestTown;
        eTown2 = eStartTown;
    }

    m_Access.Reset();
    m_Access.m_byCount = (uint8_t)SearchTownRoute(
        eTown1,
        eTown2,
        m_Access.m_abyRoute,
        m_Access.GetMaxCount(),
        eForce);
    if (m_Access.m_byCount > 0) {
        return StartRoute(eStartTown, eDestTown);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f4330
BOOL CTownNavigator::StartRoute(ETown eStartTown, ETown eDestTown)
{
    Reset();
    m_byStartTown.m_byVal = TownToByte(eStartTown);
    m_byDestTown.m_byVal = TownToByte(eDestTown);
    SRouteArray* pArr = GetRouteArray();
    if (eStartTown < eDestTown) {
        return SetRoute(pArr->GetFirstRoute(), eStartTown);
    } else {
        return SetRoute(pArr->GetLastRoute(), eStartTown);
    }
}

// FUNCTION: DK4HD 0x1401f4420
ETown CRouteNavigator::GetDestTown() const
{
    SRoute* pRoute = GetRoute(m_byRoute.Get());
    if (m_byEndLocator.m_byVal == 0) {
        return pRoute->GetTownA();
    } else {
        return pRoute->GetTownB();
    }
}

// FUNCTION: DK4HD 0x1401f44a0
ETown CTownNavigator::GetDestTown() const
{
    return m_byDestTown.Get();
}

// FUNCTION: DK4HD 0x1401f44f0
int CTownRoute::GetConnectTowns(ETown eTown, ETown* paeOut) const
{
    const STownNeighbor* pNeighbor = &m_aTown[eTown];
    for (int i = 0; i < pNeighbor->GetCount(); ++i) {
        paeOut[i] = pNeighbor->m_aData[i].Get();
    }
    return pNeighbor->GetCount();
}

// FUNCTION: DK4HD 0x1401f45b0
ERoute SRouteArray::GetLastRoute() const
{
    return GetRoute(GetCount() - 1);
}

// FUNCTION: DK4HD 0x1401f4620
ETown SRoute::GetTownB() const
{
    return ExtractLocatorID(m_anLocator[5]);
}

// FUNCTION: DK4HD 0x1401f4670
ETown SRoute::GetTownA() const
{
    return ExtractLocatorID(m_anLocator[0]);
}

// FUNCTION: DK4HD 0x1401f46c0
ERoute SRoute::GetID() const
{
    ERoute eRoute = (ERoute)(this - g_RouteArrays);
    return eRoute;
}

// FUNCTION: DK4HD 0x1401f4720
CLocator* CRouteNavigator::GetCurLocator() const
{
    int nId = GetCurLocatorID();
    if (nId != -1) {
        return (CLocator*)GetLocatorByKey(nId);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401f4780
int CRouteNavigator::GetCurLocatorID() const
{
    if (m_byRoute.m_byVal != INVALID_ROUTE && m_byCurLocator.m_byVal != INVALID_ROUTELOCATOR) {
        SRoute* pRoute = GetRoute(m_byRoute.Get());
        return pRoute->GetLocatorID(m_byCurLocator.Get());
    }
    return -1;
}

// FUNCTION: DK4HD 0x1401f4830
DWORD SRoute::GetDist() const
{
    return m_dwDist;
}

// FUNCTION: DK4HD 0x1401f4850
CLocator* SRoute::GetLocator(ERouteLocator eLoc) const
{
    int nId = GetLocatorID(eLoc);
    if (nId != -1) {
        return (CLocator*)GetLocatorByKey(nId);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401f48c0
CLocator* CRouteNavigator::GetNextLocatorObj() const
{
    int nId = GetNextLocatorID();
    if (nId != -1) {
        return (CLocator*)GetLocatorByKey(nId);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401f4920
int SRoute::GetLocatorID(ERouteLocator eLoc) const
{
    return m_anLocator[eLoc];
}

// FUNCTION: DK4HD 0x1401f4940
int CRouteNavigator::GetNextLocatorID() const
{
    if (m_byRoute.m_byVal != INVALID_ROUTE && m_byNextLocator.m_byVal != INVALID_ROUTELOCATOR) {
        SRoute* pRoute = GetRoute(m_byRoute.Get());
        return pRoute->GetLocatorID(m_byNextLocator.Get());
    }
    return -1;
}

// FUNCTION: DK4HD 0x1401f49f0
ETown ExtractLocatorID(int nLocatorId)
{
    return (ETown)(nLocatorId & 0x00FFFFFF);
}

// FUNCTION: DK4HD 0x1401f4a10
int SRoute::GetPoints(SPoint* pOut) const
{
    int nCount = 0;
    for (ERouteLocator eRouteLocator = ROUTELOCATOR_START; eRouteLocator < NUM_ROUTELOCATOR; ++eRouteLocator) {
        if (m_anLocator[eRouteLocator] != -1) {
            pOut[nCount] = ((CLocator*)GetLocatorByKey(m_anLocator[eRouteLocator]))->GetHarbourPos();
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401f4b00
ERouteLocator SRoute::GetNextLocator(ERouteLocator eCur, ERouteLocator eEnd) const
{
    if (eCur != eEnd) {
        if (eCur < eEnd) {
            do {
                eCur = (ERouteLocator)((int)eCur + 1);
            } while (eCur < NUM_ROUTELOCATOR && m_anLocator[eCur] == -1);
            if (eCur < NUM_ROUTELOCATOR) {
                return eCur;
            }
        } else {
            do {
                eCur = (ERouteLocator)((int)eCur - 1);
            } while (eCur >= 0 && m_anLocator[eCur] == -1);
            if (eCur >= 0) {
                return eCur;
            }
        }
    }
    return INVALID_ROUTELOCATOR;
}

// FUNCTION: DK4HD 0x1401f4bb0
ERoute SRouteArray::GetNextRoute(ERoute eRoute) const
{
    int nMax = GetCount() - 1;
    for (int i = 0; i < nMax; ++i) {
        if (eRoute == GetRoute(i)) {
            return GetRoute(i + 1);
        }
    }
    return INVALID_ROUTE;
}

// FUNCTION: DK4HD 0x1401f4c80
int GetTownRouteStepCount(ETown eStart, ETown eDest)
{
    SRouteByte aidRoute[0x1C];
    return SearchTownRoute(eStart, eDest, aidRoute, 0x1C, INVALID_FORCE);
}

// FUNCTION: DK4HD 0x1401f4d30
ETown SRoute::GetOtherTown(ETown eTown) const
{
    if (GetTownA() == eTown) {
        return GetTownB();
    } else if (GetTownB() == eTown) {
        return GetTownA();
    } else {
        return INVALID_TOWN;
    }
}

// FUNCTION: DK4HD 0x1401f4dc0
ERoute SRouteArray::GetPrevRoute(ERoute eRoute) const
{
    int nMax = GetCount() - 1;
    for (int i = nMax; i > 0; --i) {
        if (eRoute == GetRoute(i)) {
            return GetRoute(i - 1);
        }
    }
    return INVALID_ROUTE;
}

// FUNCTION: DK4HD 0x1401f4e90
SRoute* GetRoute(ERoute eRoute)
{
    if (eRoute >= ROUTE_MIN && eRoute < NUM_ROUTE) {
        return &g_RouteArrays[eRoute];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401f4ed0
SRouteArray* CTownNavigator::GetRouteArray()
{
    return &m_Access;
}

// FUNCTION: DK4HD 0x1401f4ef0
ERoute STownAccess::GetRoute(int nIdx) const
{
    return m_abyRoute[nIdx].Get();
}

// FUNCTION: DK4HD 0x1401f4f40
int STownAccess::GetCount() const
{
    return m_byCount;
}

// FUNCTION: DK4HD 0x1401f4f60
int STownAccess::GetMaxCount() const
{
    return 0x1C;
}

// FUNCTION: DK4HD 0x1401f4f70
ERoute SRouteArray::GetFirstRoute() const
{
    return GetRoute(0);
}

// FUNCTION: DK4HD 0x1401f4fc0
int STownNeighbor::GetCount() const
{
    return m_aData[8].m_byVal;
}

// FUNCTION: DK4HD 0x1401f4fe0
ERoute& operator++(ERoute& rVal)
{
    rVal = (ERoute)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1401f5010
ERouteLocator& operator++(ERouteLocator& rVal)
{
    rVal = (ERouteLocator)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1401f5040
inline ETown& operator++(ETown& rVal)
{
    rVal = (ETown)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1401f5070
void CTownRoute::Init()
{
    if (m_bInitialized) {
        return;
    }

    for (ERoute eRoute = ROUTE_MIN; eRoute < NUM_ROUTE; ++eRoute) {
        g_RouteArrays[eRoute].CalcDist();
    }

    DWORD dwDist = g_RouteArrays[0x3F].GetDist();
    g_RouteArrays[0x3F].SetDist(dwDist * 8 / 10);

    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        m_aTown[eTown].Reset();
    }

    for (ERoute eRoute = ROUTE_MIN; eRoute < NUM_ROUTE; ++eRoute) {
        SRoute* pRoute = GetRoute(eRoute);
        ETown eTownA = pRoute->GetTownA();
        ETown eTownB = pRoute->GetTownB();
        m_aTown[eTownA].Add(eTownB);
        m_aTown[eTownB].Add(eTownA);
    }

    m_bInitialized = TRUE;
}

// FUNCTION: DK4HD 0x1401f52b0
void SRoute::CalcDist()
{
    m_dwDist = 0;
    ERouteLocator eLoc = ROUTELOCATOR_START;
    CLocator* pPrev = NULL;

    while (eLoc != INVALID_ROUTELOCATOR) {
        CLocator* pCur = GetLocator(eLoc);
        if (pCur != NULL) {
            if (pPrev != NULL) {
                SPoint sPos1 = pPrev->GetHarbourPos();
                SPoint sPos2 = pCur->GetHarbourPos();
                SPoint2D delta = GetCrustAbsDelta(*(const SPoint2D*)&sPos1, *(const SPoint2D*)&sPos2);
                m_dwDist += IntSqrtScaled(delta.x * delta.x + delta.y * delta.y, 1);
            }
            pPrev = pCur;
        }
        eLoc = GetNextLocator(eLoc, ROUTELOCATOR_END);
    }
}

// FUNCTION: DK4HD 0x1401f5460
void InitRouteTables()
{
    for (int i = 0; i < NUM_ROUTE; ++i) {
        const SRouteInit* pRow = &s_abyRouteTable[i];
        SRoute* pRoute = &g_RouteArrays[i];
        pRoute->m_anLocator[0] = MakeLocatorKey(0, pRow->m_byTownA);
        pRoute->m_anLocator[5] = MakeLocatorKey(0, pRow->m_byTownB);
        pRoute->m_anLocator[1] = MakeLocatorKey(4, pRow->m_byJunc0);
        pRoute->m_anLocator[2] = MakeLocatorKey(4, pRow->m_byJunc1);
        pRoute->m_anLocator[3] = MakeLocatorKey(4, pRow->m_byJunc2);
        pRoute->m_anLocator[4] = MakeLocatorKey(4, pRow->m_byJunc3);
    }
}

// FUNCTION: DK4HD 0x1401f5620
BOOL CTownNavigator::IsFinished() const
{
    return IsRouteFinished() && GetRouteDestTown() == GetDestTown();
}

// FUNCTION: DK4HD 0x1401f56c0
BOOL CTownRoute::IsConnected(ETown eTownA, ETown eTownB) const
{
    const STownNeighbor* pNeighbor = &m_aTown[eTownA];
    for (int i = 0; i < pNeighbor->GetCount(); ++i) {
        if (pNeighbor->m_aData[i].m_byVal == eTownB) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f5770
BOOL SRoute::IsValidBoth() const
{
    return GetTownByID(GetTownA())->IsValid() && GetTownByID(GetTownB())->IsValid();
}

// FUNCTION: DK4HD 0x1401f5830
BOOL STownNeighbor::Contains(ETown eTown) const
{
    for (int i = 0; i < GetCount(); ++i) {
        if (eTown == m_aData[i].m_byVal) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f58c0
BOOL SRoute::IsInSeaArea(ESeaArea eArea, BOOL bBoth) const
{
    if (bBoth) {
        return GetTownByID(GetTownA())->GetSeaArea() == eArea && GetTownByID(GetTownB())->GetSeaArea() == eArea;
    } else {
        return GetTownByID(GetTownA())->GetSeaArea() == eArea || GetTownByID(GetTownB())->GetSeaArea() == eArea;
    }
}

// FUNCTION: DK4HD 0x1401f59e0
BOOL CTownNavigator::Load(CSaveDataFile* pFile)
{
    pFile->ReadByte((uint8_t*)&m_byRoute, 0);
    pFile->ReadByte((uint8_t*)&m_byCurLocator, 0);
    pFile->ReadByte((uint8_t*)&m_byNextLocator, 0);
    pFile->ReadByte((uint8_t*)&m_byEndLocator, 0);
    pFile->ReadByte((uint8_t*)&m_byStartTown, 0);
    pFile->ReadByte((uint8_t*)&m_byDestTown, 0);
    for (int i = 0; i < m_Access.GetMaxCount(); ++i) {
        pFile->ReadByte((uint8_t*)&m_Access.m_abyRoute[i], 0);
    }
    pFile->ReadByte((uint8_t*)&m_Access.m_byCount, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x1401f5b70
void STownNeighbor::Reset()
{
    m_aData[8].m_byVal = 0;
    for (int i = 0; i < 8; ++i) {
        m_aData[i].m_byVal = INVALID_TOWN;
    }
}

// FUNCTION: DK4HD 0x1401f5bf0
void STownAccess::Reset()
{
    int nMax = GetMaxCount();
    for (int i = 0; i < nMax; ++i) {
        m_abyRoute[i].m_byVal = INVALID_ROUTE;
    }
    m_byCount = 0;
}

// FUNCTION: DK4HD 0x1401f5c80
ERoute SRouteByte::Get() const
{
    return (ERoute)m_byVal;
}

// FUNCTION: DK4HD 0x1401f5ca0
uint8_t RouteToByte(const ERoute& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1401f5cc0
ERouteLocator SRouteLocatorByte::Get() const
{
    return (ERouteLocator)m_byVal;
}

// FUNCTION: DK4HD 0x1401f5ce0
uint8_t LocatorToByte(const ERouteLocator& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1401f5d00
void SRoute::SetDist(DWORD dwDist)
{
    m_dwDist = dwDist;
}

// FUNCTION: DK4HD 0x1401f5d20
BOOL CRouteNavigator::SetRoute(ERoute eRoute, ETown eStartTown)
{
    if (g_RouteArrays[eRoute].GetTownA() == eStartTown) {
        m_byRoute.m_byVal = RouteToByte(eRoute);
        m_byEndLocator.m_byVal = ROUTELOCATOR_END;
        m_byCurLocator.m_byVal = ROUTELOCATOR_START;
        m_byNextLocator.m_byVal = LocatorToByte(g_RouteArrays[eRoute].GetNextLocator(ROUTELOCATOR_START, ROUTELOCATOR_END));
        return TRUE;
    } else if (g_RouteArrays[eRoute].GetTownB() == eStartTown) {
        m_byRoute.m_byVal = RouteToByte(eRoute);
        m_byEndLocator.m_byVal = ROUTELOCATOR_START;
        m_byCurLocator.m_byVal = ROUTELOCATOR_END;
        m_byNextLocator.m_byVal = LocatorToByte(g_RouteArrays[eRoute].GetNextLocator(ROUTELOCATOR_END, ROUTELOCATOR_START));
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f5ec0
ETown STownByte::Get() const
{
    return (ETown)m_byVal;
}

// FUNCTION: DK4HD 0x1401f5ee0
inline uint8_t TownToByte(const ETown& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1401f5f00
BOOL CTownNavigator::Save(CSaveDataFile* pFile) const
{
    pFile->WriteByte((const uint8_t*)&m_byRoute, 0);
    pFile->WriteByte((const uint8_t*)&m_byCurLocator, 0);
    pFile->WriteByte((const uint8_t*)&m_byNextLocator, 0);
    pFile->WriteByte((const uint8_t*)&m_byEndLocator, 0);
    pFile->WriteByte((const uint8_t*)&m_byStartTown, 0);
    pFile->WriteByte((const uint8_t*)&m_byDestTown, 0);
    for (int i = 0; i < m_Access.GetMaxCount(); ++i) {
        pFile->WriteByte((const uint8_t*)&m_Access.m_abyRoute[i], 0);
    }
    pFile->WriteByte((const uint8_t*)&m_Access.m_byCount, 0);
    return TRUE;
}
