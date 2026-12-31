// What XShell's screens and settings are made of: each control's place and kind,
// its children, text, font, pictures and the screens its entries open. They are
// the console's data, value for value. An object's name ends in the address the
// console kept it at.
#include <xtl.h>

#include "descriptions.h"
#include "dialogs.h"
#include "grid.h"
#include "list.h"
#include "plugins.h"
#include "theme_colours.h"

// A description gives the size of its block where a pointer would go.
#define Size(bytes) reinterpret_cast<void*>(bytes)
#define Number(value) reinterpret_cast<void*>(value)

namespace {

struct TextData {
    DWORD textId;
    const FontDescription* font;
};

struct BitmapData {
    DWORD pathId, fit;
};

struct TextureData {
    DWORD fit;
};

struct FrameData {
    DWORD colour, otherColour, style;
    LONG addLeft, addRight, addTop, addBottom;
};

// A screen is named by its type and what CreateScreen gives that type.
struct SubMenuData {
    DWORD screenType;
    void* screen;
    DWORD titleId, helpId;
};

struct ValueItemData {
    DWORD helpId, titleId;
    DWORD colour[4];
    DWORD screenType;
    void* screen;
};

BitmapData bitmapData1a7c64 = {0x25, 0};

}  // namespace

extern "C" ControlDescription g_backgroundDescription[1] = {
    {{3, 0, 0, 0, 0, 640, 480, 0},
     &bitmapData1a7c64, Size(sizeof(bitmapData1a7c64)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7c9c = {0x26, 0};

}  // namespace

extern "C" ControlDescription g_otherBackgroundDescription[1] = {
    {{3, 0, 0, 0, 0, 640, 480, 0},
     &bitmapData1a7c9c, Size(sizeof(bitmapData1a7c9c)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7cd4 = {0x23, 1};

}  // namespace

extern "C" ControlDescription g_overlayDescription[1] = {
    {{3, 0, 0, 564, 142, 24, 24, 0},
     &bitmapData1a7cd4, Size(sizeof(bitmapData1a7cd4)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7d0c = {0x24, 1};

}  // namespace

extern "C" ControlDescription g_otherOverlayDescription[1] = {
    {{3, 0, 0, 564, 119, 24, 24, 0},
     &bitmapData1a7d0c, Size(sizeof(bitmapData1a7d0c)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7d44 = {0x27, 0};

}  // namespace

extern "C" ControlDescription g_hintPanelA[1] = {
    {{3, 0, 0, 0, 0, 34, 34, 0},
     &bitmapData1a7d44, Size(sizeof(bitmapData1a7d44)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7d7c = {0x28, 0};

}  // namespace

extern "C" ControlDescription g_hintPanelB[1] = {
    {{3, 0, 0, 0, 0, 34, 34, 0},
     &bitmapData1a7d7c, Size(sizeof(bitmapData1a7d7c)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7db4 = {0x29, 0};

}  // namespace

extern "C" ControlDescription g_hintPanelC[1] = {
    {{3, 0, 0, 0, 0, 34, 34, 0},
     &bitmapData1a7db4, Size(sizeof(bitmapData1a7db4)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7dec = {0x2a, 0};

}  // namespace

extern "C" ControlDescription g_hintPanelD[1] = {
    {{3, 0, 0, 0, 0, 34, 34, 0},
     &bitmapData1a7dec, Size(sizeof(bitmapData1a7dec)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7e24 = {0x2b, 0};

}  // namespace

extern "C" ControlDescription g_hintPanelE[1] = {
    {{3, 0, 0, 0, 0, 34, 34, 0},
     &bitmapData1a7e24, Size(sizeof(bitmapData1a7e24)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7e5c = {0x2c, 0};

}  // namespace

extern "C" ControlDescription g_hintPanelF[1] = {
    {{3, 0, 0, 0, 0, 34, 34, 0},
     &bitmapData1a7e5c, Size(sizeof(bitmapData1a7e5c)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7e94 = {0x33, 0};

}  // namespace

extern "C" ControlDescription g_launchDescription[1] = {
    {{3, 0, 0, 0, 0, 640, 480, 0},
     &bitmapData1a7e94, Size(sizeof(bitmapData1a7e94)), nullptr, 0}};

namespace {

BitmapData bitmapData1a7ecc = {0x34, 0};

}  // namespace

extern "C" ControlDescription g_launchLetterboxDescription[1] = {
    {{3, 0, 0, 0, 0, 640, 480, 0},
     &bitmapData1a7ecc, Size(sizeof(bitmapData1a7ecc)), nullptr, 0}};

namespace {

FontDescription font1a7b8c = {0xd, 1, 0x4e2d, colour::kHeading, 0, 1, 1, 0, 0};

TextData textData1a7f04 = {0x17, &font1a7b8c};

}  // namespace

extern "C" ControlDescription g_headingDescription[1] = {
    {{1, 0, 0, 63, 64, 311, 22, 0},
     &textData1a7f04, Size(sizeof(textData1a7f04)), nullptr, 0}};

namespace {

FontDescription font1a7bb0 = {0xe, 1, 0x4e2e, colour::kSubtitle, 0, 1, 1, 0, 0};

TextData textData1a7f3c = {3, &font1a7bb0};

}  // namespace

extern "C" ControlDescription g_titleDescription[1] = {
    {{1, 0, 0, 63, 95, 300, 20, 0},
     &textData1a7f3c, Size(sizeof(textData1a7f3c)), nullptr, 0}};

namespace {

FontDescription font1a7bd4 = {0xe, 1, 0x4e2f, colour::kFreeSpace, 0, 1, 1, 6, 0};

TextData textData1a7f74 = {3, &font1a7bd4};

}  // namespace

extern "C" ControlDescription g_freeSpaceDescription[1] = {
    {{1, 0, 0, 415, 96, 150, 97, 0},
     &textData1a7f74, Size(sizeof(textData1a7f74)), nullptr, 0}};

namespace {

FontDescription font1a7c1c = {0xe, 1, 0x4e31, colour::kStatus, 0, 1, 1, 6, 0};

TextData textData1a7fac = {3, &font1a7c1c};

}  // namespace

extern "C" ControlDescription g_versionDescription[1] = {
    {{1, 0, 0, 400, 425, 150, 20, 0},
     &textData1a7fac, Size(sizeof(textData1a7fac)), nullptr, 0}};

namespace {

FontDescription font1a7bf8 = {0xe, 1, 0x4e30, colour::kText, 0, 1, 1, 0, 0};

TextData textData1a7fe4 = {3, &font1a7bf8};

}  // namespace

extern "C" ControlDescription g_helpDescription[1] = {
    {{1, 0, 0, 80, 382, 422, 45, 0},
     &textData1a7fe4, Size(sizeof(textData1a7fe4)), nullptr, 0}};

namespace {

TextData textData1a801c = {3, &font1a7c1c};

}  // namespace

extern "C" ControlDescription g_addressDescription[1] = {
    {{1, 0, 0, 169, 425, 226, 20, 0},
     &textData1a801c, Size(sizeof(textData1a801c)), nullptr, 0}};

namespace {

FontDescription font1a7c40 = {0xe, 1, 0x4e32, colour::kButtonHint, 0, 1, 1, 6, 0};

TextData textData1a8054 = {3, &font1a7c40};

}  // namespace

extern "C" ControlDescription g_hintLineA[1] = {
    {{1, 0, 0, 513, 234, 75, 18, 0},
     &textData1a8054, Size(sizeof(textData1a8054)), nullptr, 0}};

namespace {

TextData textData1a808c = {3, &font1a7c40};

}  // namespace

extern "C" ControlDescription g_hintLineB[1] = {
    {{1, 0, 0, 513, 286, 75, 18, 0},
     &textData1a808c, Size(sizeof(textData1a808c)), nullptr, 0}};

namespace {

TextData textData1a80c4 = {3, &font1a7c40};

}  // namespace

extern "C" ControlDescription g_hintLineC[1] = {
    {{1, 0, 0, 513, 340, 75, 18, 0},
     &textData1a80c4, Size(sizeof(textData1a80c4)), nullptr, 0}};

namespace {

TextData textData1a80fc = {3, &font1a7c40};

}  // namespace

extern "C" ControlDescription g_hintLineD[1] = {
    {{1, 0, 0, 513, 392, 75, 18, 0},
     &textData1a80fc, Size(sizeof(textData1a80fc)), nullptr, 0}};

namespace {

FontDescription font1a7898 = {0xe, 1, 0x4e20, colour::kText, 0, 1, 1, 0, 0};

TextData textData1a8134 = {0x1b, &font1a7898};

ControlDescription d1a813c = {{1, 0x3e9, 0, 75, 2, 350, 29, 0},
    &textData1a8134, Size(sizeof(textData1a8134)), nullptr, 0};

FontDescription font1a78bc = {0xe, 1, 0x4e21, colour::kText, 0, 1, 1, 0, 0};

TextData textData1a816c = {0x1c, &font1a78bc};

ControlDescription d1a8174 = {{1, 0x3ea, 0, 95, 29, 330, 19, 0},
    &textData1a816c, Size(sizeof(textData1a816c)), nullptr, 0};

TextureData textureData1a81a4 = {9};

ControlDescription d1a81a8 = {{5, 0x3eb, 0, 0, 0, 54, 54, 0},
    &textureData1a81a4, Size(sizeof(textureData1a81a4)), nullptr, 0};

const void* items1a81d8_3[] = {&d1a813c, &d1a8174, &d1a81a8};

ControlList controlList1a81e4 = {3, items1a81d8_3};

}  // namespace

extern "C" ControlDescription g_titleEntryDescription[1] = {
    {{0, 0x44d, 0x65, 0, 0, 429, 56, 0},
     &controlList1a81e4, Size(sizeof(controlList1a81e4)), nullptr, 0}};

namespace {

FontDescription font1a78e0 = {0xe, 1, 0x4e22, colour::kText, 0, 1, 1, 0, 0};

TextData textData1a821c = {0x1b, &font1a78e0};

ControlDescription d1a8224 = {{1, 0x3e9, 0, 108, 2, 350, 24, 0},
    &textData1a821c, Size(sizeof(textData1a821c)), nullptr, 0};

TextureData textureData1c4d9c = {0};

ControlDescription d1a8254 = {{5, 0x3ec, 0, 75, 0, 27, 27, 0},
    &textureData1c4d9c, Size(sizeof(textureData1c4d9c)), nullptr, 0};

const void* items1a8284_2[] = {&d1a8224, &d1a8254};

ControlList controlList1a828c = {2, items1a8284_2};

}  // namespace

extern "C" ControlDescription g_otherEntryDescription[1] = {
    {{0, 0x44d, 0x65, 0, 0, 429, 27, 0},
     &controlList1a828c, Size(sizeof(controlList1a828c)), nullptr, 0}};

namespace {

BitmapData bitmapData1a82fc = {0x2e, 9};

ControlDescription d1a8304 = {{3, 0x3ee, 0, 0, 0, 54, 54, 0},
    &bitmapData1a82fc, Size(sizeof(bitmapData1a82fc)), nullptr, 0};

TextData textData1a82c4 = {0x1d, &font1a7898};

ControlDescription d1a82cc = {{1, 0x3ed, 0, 75, 2, 350, 46, 0},
    &textData1a82c4, Size(sizeof(textData1a82c4)), nullptr, 0};

const void* items1a8334_2[] = {&d1a8304, &d1a82cc};

ControlList controlList1a833c = {2, items1a8334_2};

}  // namespace

extern "C" ControlDescription g_dashboardEntryDescription[1] = {
    {{0, 0x44d, 0x65, 0, 0, 429, 56, 0},
     &controlList1a833c, Size(sizeof(controlList1a833c)), nullptr, 0}};

namespace {

TextData textData1a83e8 = {0x22, &font1a78e0};

ControlDescription d1a83f0 = {{1, 0, 0, 75, 4, 350, 52, 0},
    &textData1a83e8, Size(sizeof(textData1a83e8)), nullptr, 0};

const void* items1a8420_1[] = {&d1a83f0};

ControlList controlList1a8424 = {1, items1a8420_1};

ControlDescription d1a842c = {{0, 0x452, 0, 0, 0, 429, 56, 4},
    &controlList1a8424, Size(sizeof(controlList1a8424)), nullptr, 0};

TextData textData1a8374 = {0x21, &font1a78e0};

ControlDescription d1a837c = {{1, 0, 0, 75, 4, 350, 52, 0},
    &textData1a8374, Size(sizeof(textData1a8374)), nullptr, 0};

const void* items1a83ac_1[] = {&d1a837c};

ControlList controlList1a83b0 = {1, items1a83ac_1};

ControlDescription d1a83b8 = {{0, 0x450, 0, 0, 0, 429, 56, 5},
    &controlList1a83b0, Size(sizeof(controlList1a83b0)), nullptr, 0};

const void* items1a8540_2[] = {&d1a842c, &d1a83b8};

FrameData frameData1a845c = {colour::kHighlightEnd, colour::kHighlightStart, 0x31, 72, 0, 0, 0};

ControlDescription d1a8478 = {{6, 0x44e, 0, 0, 0, 0, 0, 0x100},
    &frameData1a845c, Size(sizeof(frameData1a845c)), nullptr, 0};

ListData listData1a8548 = {{2, items1a8540_2}, &d1a8478};

}  // namespace

extern "C" ControlDescription g_programListDescription[1] = {
    {{2, 0x44f, 0, 69, 139, 429, 225, 0},
     &listData1a8548, Size(sizeof(listData1a8548)), nullptr, 0}};

namespace {

FontDescription font1a7a90 = {0xe, 1, 0x4e28, colour::kText, 0, 1, 1, 6, 0};

TextData textData1a8584 = {0x7d1, &font1a7a90};

ControlDescription d1a858c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8584, Size(sizeof(textData1a8584)), nullptr, 0};

FrameData frameData1a85bc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a85d8 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a85bc, Size(sizeof(frameData1a85bc)), nullptr, 0};

const void* items1a8608_2[] = {&d1a858c, &d1a85d8};

ControlList controlList1a8610 = {2, items1a8608_2};

ControlDescription d1a8618 = {{0, 0x41, 0, 0, 0, 24, 24, 0},
    &controlList1a8610, Size(sizeof(controlList1a8610)), nullptr, 0};

TextData textData1a8650 = {0x7d2, &font1a7a90};

ControlDescription d1a8658 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8650, Size(sizeof(textData1a8650)), nullptr, 0};

FrameData frameData1a8688 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a86a4 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8688, Size(sizeof(frameData1a8688)), nullptr, 0};

const void* items1a86d4_2[] = {&d1a8658, &d1a86a4};

ControlList controlList1a86dc = {2, items1a86d4_2};

ControlDescription d1a86e4 = {{0, 0x42, 0, 30, 0, 24, 24, 0},
    &controlList1a86dc, Size(sizeof(controlList1a86dc)), nullptr, 0};

TextData textData1a8724 = {0x7d3, &font1a7a90};

ControlDescription d1a872c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8724, Size(sizeof(textData1a8724)), nullptr, 0};

FrameData frameData1a875c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8778 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a875c, Size(sizeof(frameData1a875c)), nullptr, 0};

const void* items1a87a8_2[] = {&d1a872c, &d1a8778};

ControlList controlList1a87b0 = {2, items1a87a8_2};

ControlDescription d1a87b8 = {{0, 0x43, 0, 60, 0, 24, 24, 0},
    &controlList1a87b0, Size(sizeof(controlList1a87b0)), nullptr, 0};

TextData textData1a87f8 = {0x7d4, &font1a7a90};

ControlDescription d1a8800 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a87f8, Size(sizeof(textData1a87f8)), nullptr, 0};

FrameData frameData1a8830 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a884c = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8830, Size(sizeof(frameData1a8830)), nullptr, 0};

const void* items1a887c_2[] = {&d1a8800, &d1a884c};

ControlList controlList1a8884 = {2, items1a887c_2};

ControlDescription d1a888c = {{0, 0x44, 0, 90, 0, 24, 24, 0},
    &controlList1a8884, Size(sizeof(controlList1a8884)), nullptr, 0};

TextData textData1a88cc = {0x7d5, &font1a7a90};

ControlDescription d1a88d4 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a88cc, Size(sizeof(textData1a88cc)), nullptr, 0};

FrameData frameData1a8904 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8920 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8904, Size(sizeof(frameData1a8904)), nullptr, 0};

const void* items1a8950_2[] = {&d1a88d4, &d1a8920};

ControlList controlList1a8958 = {2, items1a8950_2};

ControlDescription d1a8960 = {{0, 0x45, 0, 120, 0, 24, 24, 0},
    &controlList1a8958, Size(sizeof(controlList1a8958)), nullptr, 0};

TextData textData1a89a0 = {0x7d6, &font1a7a90};

ControlDescription d1a89a8 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a89a0, Size(sizeof(textData1a89a0)), nullptr, 0};

FrameData frameData1a89d8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a89f4 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a89d8, Size(sizeof(frameData1a89d8)), nullptr, 0};

const void* items1a8a24_2[] = {&d1a89a8, &d1a89f4};

ControlList controlList1a8a2c = {2, items1a8a24_2};

ControlDescription d1a8a34 = {{0, 0x46, 0, 150, 0, 24, 24, 0},
    &controlList1a8a2c, Size(sizeof(controlList1a8a2c)), nullptr, 0};

TextData textData1a8a74 = {0x7d7, &font1a7a90};

ControlDescription d1a8a7c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8a74, Size(sizeof(textData1a8a74)), nullptr, 0};

FrameData frameData1a8aac = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8ac8 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8aac, Size(sizeof(frameData1a8aac)), nullptr, 0};

const void* items1a8af8_2[] = {&d1a8a7c, &d1a8ac8};

ControlList controlList1a8b00 = {2, items1a8af8_2};

ControlDescription d1a8b08 = {{0, 0x47, 0, 180, 0, 24, 24, 0},
    &controlList1a8b00, Size(sizeof(controlList1a8b00)), nullptr, 0};

TextData textData1a8b48 = {0x7d8, &font1a7a90};

ControlDescription d1a8b50 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8b48, Size(sizeof(textData1a8b48)), nullptr, 0};

FrameData frameData1a8b80 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8b9c = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8b80, Size(sizeof(frameData1a8b80)), nullptr, 0};

const void* items1a8bcc_2[] = {&d1a8b50, &d1a8b9c};

ControlList controlList1a8bd4 = {2, items1a8bcc_2};

ControlDescription d1a8bdc = {{0, 0x48, 0, 0, 30, 24, 24, 0},
    &controlList1a8bd4, Size(sizeof(controlList1a8bd4)), nullptr, 0};

TextData textData1a8c1c = {0x7d9, &font1a7a90};

ControlDescription d1a8c24 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8c1c, Size(sizeof(textData1a8c1c)), nullptr, 0};

FrameData frameData1a8c54 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8c70 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8c54, Size(sizeof(frameData1a8c54)), nullptr, 0};

const void* items1a8ca0_2[] = {&d1a8c24, &d1a8c70};

ControlList controlList1a8ca8 = {2, items1a8ca0_2};

ControlDescription d1a8cb0 = {{0, 0x49, 0, 30, 30, 24, 24, 0},
    &controlList1a8ca8, Size(sizeof(controlList1a8ca8)), nullptr, 0};

TextData textData1a8cf0 = {0x7da, &font1a7a90};

ControlDescription d1a8cf8 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8cf0, Size(sizeof(textData1a8cf0)), nullptr, 0};

FrameData frameData1a8d28 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8d44 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8d28, Size(sizeof(frameData1a8d28)), nullptr, 0};

const void* items1a8d74_2[] = {&d1a8cf8, &d1a8d44};

ControlList controlList1a8d7c = {2, items1a8d74_2};

ControlDescription d1a8d84 = {{0, 0x4a, 0, 60, 30, 24, 24, 0},
    &controlList1a8d7c, Size(sizeof(controlList1a8d7c)), nullptr, 0};

TextData textData1a8dc4 = {0x7db, &font1a7a90};

ControlDescription d1a8dcc = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8dc4, Size(sizeof(textData1a8dc4)), nullptr, 0};

FrameData frameData1a8dfc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8e18 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8dfc, Size(sizeof(frameData1a8dfc)), nullptr, 0};

const void* items1a8e48_2[] = {&d1a8dcc, &d1a8e18};

ControlList controlList1a8e50 = {2, items1a8e48_2};

ControlDescription d1a8e58 = {{0, 0x4b, 0, 90, 30, 24, 24, 0},
    &controlList1a8e50, Size(sizeof(controlList1a8e50)), nullptr, 0};

TextData textData1a8e98 = {0x7dc, &font1a7a90};

ControlDescription d1a8ea0 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8e98, Size(sizeof(textData1a8e98)), nullptr, 0};

FrameData frameData1a8ed0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8eec = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8ed0, Size(sizeof(frameData1a8ed0)), nullptr, 0};

const void* items1a8f1c_2[] = {&d1a8ea0, &d1a8eec};

ControlList controlList1a8f24 = {2, items1a8f1c_2};

ControlDescription d1a8f2c = {{0, 0x4c, 0, 120, 30, 24, 24, 0},
    &controlList1a8f24, Size(sizeof(controlList1a8f24)), nullptr, 0};

TextData textData1a8f6c = {0x7dd, &font1a7a90};

ControlDescription d1a8f74 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a8f6c, Size(sizeof(textData1a8f6c)), nullptr, 0};

FrameData frameData1a8fa4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a8fc0 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a8fa4, Size(sizeof(frameData1a8fa4)), nullptr, 0};

const void* items1a8ff0_2[] = {&d1a8f74, &d1a8fc0};

ControlList controlList1a8ff8 = {2, items1a8ff0_2};

ControlDescription d1a9000 = {{0, 0x4d, 0, 150, 30, 24, 24, 0},
    &controlList1a8ff8, Size(sizeof(controlList1a8ff8)), nullptr, 0};

TextData textData1a9040 = {0x7de, &font1a7a90};

ControlDescription d1a9048 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9040, Size(sizeof(textData1a9040)), nullptr, 0};

FrameData frameData1a9078 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9094 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9078, Size(sizeof(frameData1a9078)), nullptr, 0};

const void* items1a90c4_2[] = {&d1a9048, &d1a9094};

ControlList controlList1a90cc = {2, items1a90c4_2};

ControlDescription d1a90d4 = {{0, 0x4e, 0, 180, 30, 24, 24, 0},
    &controlList1a90cc, Size(sizeof(controlList1a90cc)), nullptr, 0};

TextData textData1a9114 = {0x7df, &font1a7a90};

ControlDescription d1a911c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9114, Size(sizeof(textData1a9114)), nullptr, 0};

FrameData frameData1a914c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9168 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a914c, Size(sizeof(frameData1a914c)), nullptr, 0};

const void* items1a9198_2[] = {&d1a911c, &d1a9168};

ControlList controlList1a91a0 = {2, items1a9198_2};

ControlDescription d1a91a8 = {{0, 0x4f, 0, 0, 60, 24, 24, 0},
    &controlList1a91a0, Size(sizeof(controlList1a91a0)), nullptr, 0};

TextData textData1a91e8 = {0x7e0, &font1a7a90};

ControlDescription d1a91f0 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a91e8, Size(sizeof(textData1a91e8)), nullptr, 0};

FrameData frameData1a9220 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a923c = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9220, Size(sizeof(frameData1a9220)), nullptr, 0};

const void* items1a926c_2[] = {&d1a91f0, &d1a923c};

ControlList controlList1a9274 = {2, items1a926c_2};

ControlDescription d1a927c = {{0, 0x50, 0, 30, 60, 24, 24, 0},
    &controlList1a9274, Size(sizeof(controlList1a9274)), nullptr, 0};

TextData textData1a92bc = {0x7e1, &font1a7a90};

ControlDescription d1a92c4 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a92bc, Size(sizeof(textData1a92bc)), nullptr, 0};

FrameData frameData1a92f4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9310 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a92f4, Size(sizeof(frameData1a92f4)), nullptr, 0};

const void* items1a9340_2[] = {&d1a92c4, &d1a9310};

ControlList controlList1a9348 = {2, items1a9340_2};

ControlDescription d1a9350 = {{0, 0x51, 0, 60, 60, 24, 24, 0},
    &controlList1a9348, Size(sizeof(controlList1a9348)), nullptr, 0};

TextData textData1a9390 = {0x7e2, &font1a7a90};

ControlDescription d1a9398 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9390, Size(sizeof(textData1a9390)), nullptr, 0};

FrameData frameData1a93c8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a93e4 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a93c8, Size(sizeof(frameData1a93c8)), nullptr, 0};

const void* items1a9414_2[] = {&d1a9398, &d1a93e4};

ControlList controlList1a941c = {2, items1a9414_2};

ControlDescription d1a9424 = {{0, 0x52, 0, 90, 60, 24, 24, 0},
    &controlList1a941c, Size(sizeof(controlList1a941c)), nullptr, 0};

TextData textData1a9464 = {0x7e3, &font1a7a90};

ControlDescription d1a946c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9464, Size(sizeof(textData1a9464)), nullptr, 0};

FrameData frameData1a949c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a94b8 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a949c, Size(sizeof(frameData1a949c)), nullptr, 0};

const void* items1a94e8_2[] = {&d1a946c, &d1a94b8};

ControlList controlList1a94f0 = {2, items1a94e8_2};

ControlDescription d1a94f8 = {{0, 0x53, 0, 120, 60, 24, 24, 0},
    &controlList1a94f0, Size(sizeof(controlList1a94f0)), nullptr, 0};

TextData textData1a9538 = {0x7e4, &font1a7a90};

ControlDescription d1a9540 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9538, Size(sizeof(textData1a9538)), nullptr, 0};

FrameData frameData1a9570 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a958c = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9570, Size(sizeof(frameData1a9570)), nullptr, 0};

const void* items1a95bc_2[] = {&d1a9540, &d1a958c};

ControlList controlList1a95c4 = {2, items1a95bc_2};

ControlDescription d1a95cc = {{0, 0x54, 0, 150, 60, 24, 24, 0},
    &controlList1a95c4, Size(sizeof(controlList1a95c4)), nullptr, 0};

TextData textData1a960c = {0x7e5, &font1a7a90};

ControlDescription d1a9614 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a960c, Size(sizeof(textData1a960c)), nullptr, 0};

FrameData frameData1a9644 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9660 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9644, Size(sizeof(frameData1a9644)), nullptr, 0};

const void* items1a9690_2[] = {&d1a9614, &d1a9660};

ControlList controlList1a9698 = {2, items1a9690_2};

ControlDescription d1a96a0 = {{0, 0x55, 0, 180, 60, 24, 24, 0},
    &controlList1a9698, Size(sizeof(controlList1a9698)), nullptr, 0};

TextData textData1a96e0 = {0x7e6, &font1a7a90};

ControlDescription d1a96e8 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a96e0, Size(sizeof(textData1a96e0)), nullptr, 0};

FrameData frameData1a9718 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9734 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9718, Size(sizeof(frameData1a9718)), nullptr, 0};

const void* items1a9764_2[] = {&d1a96e8, &d1a9734};

ControlList controlList1a976c = {2, items1a9764_2};

ControlDescription d1a9774 = {{0, 0x56, 0, 0, 90, 24, 24, 0},
    &controlList1a976c, Size(sizeof(controlList1a976c)), nullptr, 0};

TextData textData1a97b4 = {0x7e7, &font1a7a90};

ControlDescription d1a97bc = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a97b4, Size(sizeof(textData1a97b4)), nullptr, 0};

FrameData frameData1a97ec = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9808 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a97ec, Size(sizeof(frameData1a97ec)), nullptr, 0};

const void* items1a9838_2[] = {&d1a97bc, &d1a9808};

ControlList controlList1a9840 = {2, items1a9838_2};

ControlDescription d1a9848 = {{0, 0x57, 0, 30, 90, 24, 24, 0},
    &controlList1a9840, Size(sizeof(controlList1a9840)), nullptr, 0};

TextData textData1a9888 = {0x7e8, &font1a7a90};

ControlDescription d1a9890 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9888, Size(sizeof(textData1a9888)), nullptr, 0};

FrameData frameData1a98c0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a98dc = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a98c0, Size(sizeof(frameData1a98c0)), nullptr, 0};

const void* items1a990c_2[] = {&d1a9890, &d1a98dc};

ControlList controlList1a9914 = {2, items1a990c_2};

ControlDescription d1a991c = {{0, 0x58, 0, 60, 90, 24, 24, 0},
    &controlList1a9914, Size(sizeof(controlList1a9914)), nullptr, 0};

TextData textData1a995c = {0x7e9, &font1a7a90};

ControlDescription d1a9964 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a995c, Size(sizeof(textData1a995c)), nullptr, 0};

FrameData frameData1a9994 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a99b0 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9994, Size(sizeof(frameData1a9994)), nullptr, 0};

const void* items1a99e0_2[] = {&d1a9964, &d1a99b0};

ControlList controlList1a99e8 = {2, items1a99e0_2};

ControlDescription d1a99f0 = {{0, 0x59, 0, 90, 90, 24, 24, 0},
    &controlList1a99e8, Size(sizeof(controlList1a99e8)), nullptr, 0};

TextData textData1a9a30 = {0x7ea, &font1a7a90};

ControlDescription d1a9a38 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9a30, Size(sizeof(textData1a9a30)), nullptr, 0};

FrameData frameData1a9a68 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9a84 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9a68, Size(sizeof(frameData1a9a68)), nullptr, 0};

const void* items1a9ab4_2[] = {&d1a9a38, &d1a9a84};

ControlList controlList1a9abc = {2, items1a9ab4_2};

ControlDescription d1a9ac4 = {{0, 0x5a, 0, 120, 90, 24, 24, 0},
    &controlList1a9abc, Size(sizeof(controlList1a9abc)), nullptr, 0};

TextData textData1a9b04 = {0x7eb, &font1a7a90};

ControlDescription d1a9b0c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9b04, Size(sizeof(textData1a9b04)), nullptr, 0};

FrameData frameData1a9b3c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9b58 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9b3c, Size(sizeof(frameData1a9b3c)), nullptr, 0};

const void* items1a9b88_2[] = {&d1a9b0c, &d1a9b58};

ControlList controlList1a9b90 = {2, items1a9b88_2};

ControlDescription d1a9b98 = {{0, 0x5f, 0, 150, 90, 24, 24, 0},
    &controlList1a9b90, Size(sizeof(controlList1a9b90)), nullptr, 0};

TextData textData1a9bd8 = {0x7ec, &font1a7a90};

ControlDescription d1a9be0 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9bd8, Size(sizeof(textData1a9bd8)), nullptr, 0};

FrameData frameData1a9c10 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9c2c = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9c10, Size(sizeof(frameData1a9c10)), nullptr, 0};

const void* items1a9c5c_2[] = {&d1a9be0, &d1a9c2c};

ControlList controlList1a9c64 = {2, items1a9c5c_2};

ControlDescription d1a9c6c = {{0, 0x2d, 0, 180, 90, 24, 24, 0},
    &controlList1a9c64, Size(sizeof(controlList1a9c64)), nullptr, 0};

TextData textData1a9cac = {0x7f3, &font1a7a90};

ControlDescription d1a9cb4 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9cac, Size(sizeof(textData1a9cac)), nullptr, 0};

FrameData frameData1a9ce4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9d00 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9ce4, Size(sizeof(frameData1a9ce4)), nullptr, 0};

const void* items1a9d30_2[] = {&d1a9cb4, &d1a9d00};

ControlList controlList1a9d38 = {2, items1a9d30_2};

ControlDescription d1a9d40 = {{0, 0x37, 0, 220, 0, 24, 24, 0},
    &controlList1a9d38, Size(sizeof(controlList1a9d38)), nullptr, 0};

TextData textData1a9d80 = {0x7f4, &font1a7a90};

ControlDescription d1a9d88 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9d80, Size(sizeof(textData1a9d80)), nullptr, 0};

FrameData frameData1a9db8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9dd4 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9db8, Size(sizeof(frameData1a9db8)), nullptr, 0};

const void* items1a9e04_2[] = {&d1a9d88, &d1a9dd4};

ControlList controlList1a9e0c = {2, items1a9e04_2};

ControlDescription d1a9e14 = {{0, 0x38, 0, 250, 0, 24, 24, 0},
    &controlList1a9e0c, Size(sizeof(controlList1a9e0c)), nullptr, 0};

TextData textData1a9e54 = {0x7f5, &font1a7a90};

ControlDescription d1a9e5c = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9e54, Size(sizeof(textData1a9e54)), nullptr, 0};

FrameData frameData1a9e8c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9ea8 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9e8c, Size(sizeof(frameData1a9e8c)), nullptr, 0};

const void* items1a9ed8_2[] = {&d1a9e5c, &d1a9ea8};

ControlList controlList1a9ee0 = {2, items1a9ed8_2};

ControlDescription d1a9ee8 = {{0, 0x39, 0, 280, 0, 24, 24, 0},
    &controlList1a9ee0, Size(sizeof(controlList1a9ee0)), nullptr, 0};

TextData textData1a9f28 = {0x7f0, &font1a7a90};

ControlDescription d1a9f30 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9f28, Size(sizeof(textData1a9f28)), nullptr, 0};

FrameData frameData1a9f60 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1a9f7c = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1a9f60, Size(sizeof(frameData1a9f60)), nullptr, 0};

const void* items1a9fac_2[] = {&d1a9f30, &d1a9f7c};

ControlList controlList1a9fb4 = {2, items1a9fac_2};

ControlDescription d1a9fbc = {{0, 0x34, 0, 220, 30, 24, 24, 0},
    &controlList1a9fb4, Size(sizeof(controlList1a9fb4)), nullptr, 0};

TextData textData1a9ffc = {0x7f1, &font1a7a90};

ControlDescription d1aa004 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1a9ffc, Size(sizeof(textData1a9ffc)), nullptr, 0};

FrameData frameData1aa034 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa050 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1aa034, Size(sizeof(frameData1aa034)), nullptr, 0};

const void* items1aa080_2[] = {&d1aa004, &d1aa050};

ControlList controlList1aa088 = {2, items1aa080_2};

ControlDescription d1aa090 = {{0, 0x35, 0, 250, 30, 24, 24, 0},
    &controlList1aa088, Size(sizeof(controlList1aa088)), nullptr, 0};

TextData textData1aa0d0 = {0x7f2, &font1a7a90};

ControlDescription d1aa0d8 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1aa0d0, Size(sizeof(textData1aa0d0)), nullptr, 0};

FrameData frameData1aa108 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa124 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1aa108, Size(sizeof(frameData1aa108)), nullptr, 0};

const void* items1aa154_2[] = {&d1aa0d8, &d1aa124};

ControlList controlList1aa15c = {2, items1aa154_2};

ControlDescription d1aa164 = {{0, 0x36, 0, 280, 30, 24, 24, 0},
    &controlList1aa15c, Size(sizeof(controlList1aa15c)), nullptr, 0};

TextData textData1aa1a4 = {0x7ed, &font1a7a90};

ControlDescription d1aa1ac = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1aa1a4, Size(sizeof(textData1aa1a4)), nullptr, 0};

FrameData frameData1aa1dc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa1f8 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1aa1dc, Size(sizeof(frameData1aa1dc)), nullptr, 0};

const void* items1aa228_2[] = {&d1aa1ac, &d1aa1f8};

ControlList controlList1aa230 = {2, items1aa228_2};

ControlDescription d1aa238 = {{0, 0x31, 0, 220, 60, 24, 24, 0},
    &controlList1aa230, Size(sizeof(controlList1aa230)), nullptr, 0};

TextData textData1aa278 = {0x7ee, &font1a7a90};

ControlDescription d1aa280 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1aa278, Size(sizeof(textData1aa278)), nullptr, 0};

FrameData frameData1aa2b0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa2cc = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1aa2b0, Size(sizeof(frameData1aa2b0)), nullptr, 0};

const void* items1aa2fc_2[] = {&d1aa280, &d1aa2cc};

ControlList controlList1aa304 = {2, items1aa2fc_2};

ControlDescription d1aa30c = {{0, 0x32, 0, 250, 60, 24, 24, 0},
    &controlList1aa304, Size(sizeof(controlList1aa304)), nullptr, 0};

TextData textData1aa34c = {0x7ef, &font1a7a90};

ControlDescription d1aa354 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1aa34c, Size(sizeof(textData1aa34c)), nullptr, 0};

FrameData frameData1aa384 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa3a0 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1aa384, Size(sizeof(frameData1aa384)), nullptr, 0};

const void* items1aa3d0_2[] = {&d1aa354, &d1aa3a0};

ControlList controlList1aa3d8 = {2, items1aa3d0_2};

ControlDescription d1aa3e0 = {{0, 0x33, 0, 280, 60, 24, 24, 0},
    &controlList1aa3d8, Size(sizeof(controlList1aa3d8)), nullptr, 0};

TextData textData1aa420 = {0x7f6, &font1a7a90};

ControlDescription d1aa428 = {{1, 1, 0, 0, 4, 54, 20, 0},
    &textData1aa420, Size(sizeof(textData1aa420)), nullptr, 0};

FrameData frameData1aa458 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa474 = {{6, 3, 0, 0, 0, 54, 24, 0},
    &frameData1aa458, Size(sizeof(frameData1aa458)), nullptr, 0};

const void* items1aa4a4_2[] = {&d1aa428, &d1aa474};

ControlList controlList1aa4ac = {2, items1aa4a4_2};

ControlDescription d1aa4b4 = {{0, 0x30, 0, 220, 90, 54, 24, 0},
    &controlList1aa4ac, Size(sizeof(controlList1aa4ac)), nullptr, 0};

TextData textData1aa4fc = {0x7f7, &font1a7a90};

ControlDescription d1aa504 = {{1, 1, 0, 0, 4, 24, 20, 0},
    &textData1aa4fc, Size(sizeof(textData1aa4fc)), nullptr, 0};

FrameData frameData1aa534 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa550 = {{6, 3, 0, 0, 0, 24, 24, 0},
    &frameData1aa534, Size(sizeof(frameData1aa534)), nullptr, 0};

const void* items1aa580_2[] = {&d1aa504, &d1aa550};

ControlList controlList1aa588 = {2, items1aa580_2};

ControlDescription d1aa590 = {{0, 0x2e, 0, 280, 90, 24, 24, 0},
    &controlList1aa588, Size(sizeof(controlList1aa588)), nullptr, 0};

FontDescription font1a7ab4 = {0xe, 1, 0x4e29, colour::kText, 0, 1, 1, 6, 0};

TextData textData1aa5d0 = {0x7f8, &font1a7ab4};

ControlDescription d1aa5d8 = {{1, 1, 0, 0, 4, 84, 20, 0},
    &textData1aa5d0, Size(sizeof(textData1aa5d0)), nullptr, 0};

FrameData frameData1aa608 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa624 = {{6, 3, 0, 0, 0, 84, 24, 0},
    &frameData1aa608, Size(sizeof(frameData1aa608)), nullptr, 0};

const void* items1aa654_2[] = {&d1aa5d8, &d1aa624};

ControlList controlList1aa65c = {2, items1aa654_2};

ControlDescription d1aa664 = {{0, 0xbb8, 0, 220, 120, 84, 24, 0},
    &controlList1aa65c, Size(sizeof(controlList1aa65c)), nullptr, 0};

TextData textData1aa6b4 = {0x7f9, &font1a7ab4};

ControlDescription d1aa6bc = {{1, 1, 0, 0, 4, 114, 20, 0},
    &textData1aa6b4, Size(sizeof(textData1aa6b4)), nullptr, 0};

FrameData frameData1aa6ec = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa708 = {{6, 3, 0, 0, 0, 114, 24, 0},
    &frameData1aa6ec, Size(sizeof(frameData1aa6ec)), nullptr, 0};

const void* items1aa738_2[] = {&d1aa6bc, &d1aa708};

ControlList controlList1aa740 = {2, items1aa738_2};

ControlDescription d1aa748 = {{0, 0x20, 0, 30, 120, 114, 24, 0},
    &controlList1aa740, Size(sizeof(controlList1aa740)), nullptr, 0};

TextData textData1aa7a0 = {0x7fc, &font1a7ab4};

ControlDescription d1aa7a8 = {{1, 1, 0, 0, 4, 54, 20, 0},
    &textData1aa7a0, Size(sizeof(textData1aa7a0)), nullptr, 0};

FrameData frameData1aa7d8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa7f4 = {{6, 3, 0, 0, 0, 54, 24, 0},
    &frameData1aa7d8, Size(sizeof(frameData1aa7d8)), nullptr, 0};

const void* items1aa824_2[] = {&d1aa7a8, &d1aa7f4};

ControlList controlList1aa82c = {2, items1aa824_2};

ControlDescription d1aa834 = {{0, 0xbbb, 0, 150, 120, 54, 24, 0},
    &controlList1aa82c, Size(sizeof(controlList1aa82c)), nullptr, 0};

TextData textData1aa87c = {0x7fa, &font1a7ab4};

ControlDescription d1aa884 = {{1, 1, 0, 0, 4, 86, 20, 0},
    &textData1aa87c, Size(sizeof(textData1aa87c)), nullptr, 0};

FrameData frameData1aa8b4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa8d0 = {{6, 3, 0, 0, 0, 86, 24, 0},
    &frameData1aa8b4, Size(sizeof(frameData1aa8b4)), nullptr, 0};

const void* items1aa900_2[] = {&d1aa884, &d1aa8d0};

ControlList controlList1aa908 = {2, items1aa900_2};

ControlDescription d1aa910 = {{0, 0xbb9, 0, 320, 0, 86, 24, 0},
    &controlList1aa908, Size(sizeof(controlList1aa908)), nullptr, 0};

TextData textData1aa950 = {0x7fb, &font1a7ab4};

ControlDescription d1aa958 = {{1, 1, 0, 0, 4, 86, 20, 0},
    &textData1aa950, Size(sizeof(textData1aa950)), nullptr, 0};

FrameData frameData1aa988 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aa9a4 = {{6, 3, 0, 0, 0, 86, 24, 0},
    &frameData1aa988, Size(sizeof(frameData1aa988)), nullptr, 0};

const void* items1aa9d4_2[] = {&d1aa958, &d1aa9a4};

ControlList controlList1aa9dc = {2, items1aa9d4_2};

ControlDescription d1aa9e4 = {{0, 0xbba, 0, 320, 30, 86, 24, 0},
    &controlList1aa9dc, Size(sizeof(controlList1aa9dc)), nullptr, 0};

TextData textData1aaa24 = {0x7fd, &font1a7ab4};

ControlDescription d1aaa2c = {{1, 1, 0, 0, 4, 86, 20, 0},
    &textData1aaa24, Size(sizeof(textData1aaa24)), nullptr, 0};

FrameData frameData1aaa5c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aaa78 = {{6, 3, 0, 0, 0, 86, 24, 0},
    &frameData1aaa5c, Size(sizeof(frameData1aaa5c)), nullptr, 0};

const void* items1aaaa8_2[] = {&d1aaa2c, &d1aaa78};

ControlList controlList1aaab0 = {2, items1aaaa8_2};

ControlDescription d1aaab8 = {{0, 0xbbc, 0, 320, 60, 86, 24, 0},
    &controlList1aaab0, Size(sizeof(controlList1aaab0)), nullptr, 0};

TextData textData1aaaf8 = {0x7fe, &font1a7ab4};

ControlDescription d1aab00 = {{1, 1, 0, 0, 4, 86, 20, 0},
    &textData1aaaf8, Size(sizeof(textData1aaaf8)), nullptr, 0};

FrameData frameData1aab30 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aab4c = {{6, 3, 0, 0, 0, 86, 24, 0},
    &frameData1aab30, Size(sizeof(frameData1aab30)), nullptr, 0};

const void* items1aab7c_2[] = {&d1aab00, &d1aab4c};

ControlList controlList1aab84 = {2, items1aab7c_2};

ControlDescription d1aab8c = {{0, 0xbbd, 0, 320, 120, 86, 24, 0},
    &controlList1aab84, Size(sizeof(controlList1aab84)), nullptr, 0};

const void* items1aac88_46[] = {&d1a8618, &d1a86e4, &d1a87b8, &d1a888c, &d1a8960, &d1a8a34, &d1a8b08, &d1a8bdc, &d1a8cb0, &d1a8d84, &d1a8e58, &d1a8f2c, &d1a9000, &d1a90d4, &d1a91a8, &d1a927c, &d1a9350, &d1a9424, &d1a94f8, &d1a95cc, &d1a96a0, &d1a9774, &d1a9848, &d1a991c, &d1a99f0, &d1a9ac4, &d1a9b98, &d1a9c6c, &d1a9d40, &d1a9e14, &d1a9ee8, &d1a9fbc, &d1aa090, &d1aa164, &d1aa238, &d1aa30c, &d1aa3e0, &d1aa4b4, &d1aa590, &d1aa664, &d1aa748, &d1aa834, &d1aa910, &d1aa9e4, &d1aaab8, &d1aab8c};

const GridCell cells1c4da0_1[] = {{0, 0}};

const GridChildCells covers1a8648 = {1, cells1c4da0_1};

const GridCell cells1a8714_1[] = {{1, 0}};

const GridChildCells covers1a871c = {1, cells1a8714_1};

const GridCell cells1a87e8_1[] = {{2, 0}};

const GridChildCells covers1a87f0 = {1, cells1a87e8_1};

const GridCell cells1a88bc_1[] = {{3, 0}};

const GridChildCells covers1a88c4 = {1, cells1a88bc_1};

const GridCell cells1a8990_1[] = {{4, 0}};

const GridChildCells covers1a8998 = {1, cells1a8990_1};

const GridCell cells1a8a64_1[] = {{5, 0}};

const GridChildCells covers1a8a6c = {1, cells1a8a64_1};

const GridCell cells1a8b38_1[] = {{6, 0}};

const GridChildCells covers1a8b40 = {1, cells1a8b38_1};

const GridCell cells1a8c0c_1[] = {{0, 1}};

const GridChildCells covers1a8c14 = {1, cells1a8c0c_1};

const GridCell cells1a8ce0_1[] = {{1, 1}};

const GridChildCells covers1a8ce8 = {1, cells1a8ce0_1};

const GridCell cells1a8db4_1[] = {{2, 1}};

const GridChildCells covers1a8dbc = {1, cells1a8db4_1};

const GridCell cells1a8e88_1[] = {{3, 1}};

const GridChildCells covers1a8e90 = {1, cells1a8e88_1};

const GridCell cells1a8f5c_1[] = {{4, 1}};

const GridChildCells covers1a8f64 = {1, cells1a8f5c_1};

const GridCell cells1a9030_1[] = {{5, 1}};

const GridChildCells covers1a9038 = {1, cells1a9030_1};

const GridCell cells1a9104_1[] = {{6, 1}};

const GridChildCells covers1a910c = {1, cells1a9104_1};

const GridCell cells1a91d8_1[] = {{0, 2}};

const GridChildCells covers1a91e0 = {1, cells1a91d8_1};

const GridCell cells1a92ac_1[] = {{1, 2}};

const GridChildCells covers1a92b4 = {1, cells1a92ac_1};

const GridCell cells1a9380_1[] = {{2, 2}};

const GridChildCells covers1a9388 = {1, cells1a9380_1};

const GridCell cells1a9454_1[] = {{3, 2}};

const GridChildCells covers1a945c = {1, cells1a9454_1};

const GridCell cells1a9528_1[] = {{4, 2}};

const GridChildCells covers1a9530 = {1, cells1a9528_1};

const GridCell cells1a95fc_1[] = {{5, 2}};

const GridChildCells covers1a9604 = {1, cells1a95fc_1};

const GridCell cells1a96d0_1[] = {{6, 2}};

const GridChildCells covers1a96d8 = {1, cells1a96d0_1};

const GridCell cells1a97a4_1[] = {{0, 3}};

const GridChildCells covers1a97ac = {1, cells1a97a4_1};

const GridCell cells1a9878_1[] = {{1, 3}};

const GridChildCells covers1a9880 = {1, cells1a9878_1};

const GridCell cells1a994c_1[] = {{2, 3}};

const GridChildCells covers1a9954 = {1, cells1a994c_1};

const GridCell cells1a9a20_1[] = {{3, 3}};

const GridChildCells covers1a9a28 = {1, cells1a9a20_1};

const GridCell cells1a9af4_1[] = {{4, 3}};

const GridChildCells covers1a9afc = {1, cells1a9af4_1};

const GridCell cells1a9bc8_1[] = {{5, 3}};

const GridChildCells covers1a9bd0 = {1, cells1a9bc8_1};

const GridCell cells1a9c9c_1[] = {{6, 3}};

const GridChildCells covers1a9ca4 = {1, cells1a9c9c_1};

const GridCell cells1a9d70_1[] = {{7, 0}};

const GridChildCells covers1a9d78 = {1, cells1a9d70_1};

const GridCell cells1a9e44_1[] = {{8, 0}};

const GridChildCells covers1a9e4c = {1, cells1a9e44_1};

const GridCell cells1a9f18_1[] = {{9, 0}};

const GridChildCells covers1a9f20 = {1, cells1a9f18_1};

const GridCell cells1a9fec_1[] = {{7, 1}};

const GridChildCells covers1a9ff4 = {1, cells1a9fec_1};

const GridCell cells1aa0c0_1[] = {{8, 1}};

const GridChildCells covers1aa0c8 = {1, cells1aa0c0_1};

const GridCell cells1aa194_1[] = {{9, 1}};

const GridChildCells covers1aa19c = {1, cells1aa194_1};

const GridCell cells1aa268_1[] = {{7, 2}};

const GridChildCells covers1aa270 = {1, cells1aa268_1};

const GridCell cells1aa33c_1[] = {{8, 2}};

const GridChildCells covers1aa344 = {1, cells1aa33c_1};

const GridCell cells1aa410_1[] = {{9, 2}};

const GridChildCells covers1aa418 = {1, cells1aa410_1};

const GridCell cells1aa4e4_2[] = {{7, 3}, {8, 3}};

const GridChildCells covers1aa4f4 = {2, cells1aa4e4_2};

const GridCell cells1aa5c0_1[] = {{9, 3}};

const GridChildCells covers1aa5c8 = {1, cells1aa5c0_1};

const GridCell cells1aa694_3[] = {{7, 4}, {8, 4}, {9, 4}};

const GridChildCells covers1aa6ac = {3, cells1aa694_3};

const GridCell cells1aa778_4[] = {{1, 4}, {2, 4}, {3, 4}, {4, 4}};

const GridChildCells covers1aa798 = {4, cells1aa778_4};

const GridCell cells1aa864_2[] = {{5, 4}, {6, 4}};

const GridChildCells covers1aa874 = {2, cells1aa864_2};

const GridCell cells1aa940_1[] = {{10, 0}};

const GridChildCells covers1aa948 = {1, cells1aa940_1};

const GridCell cells1aaa14_1[] = {{10, 1}};

const GridChildCells covers1aaa1c = {1, cells1aaa14_1};

const GridCell cells1aaae8_1[] = {{10, 2}};

const GridChildCells covers1aaaf0 = {1, cells1aaae8_1};

const GridCell cells1aabbc_1[] = {{10, 4}};

const GridChildCells covers1aabc4 = {1, cells1aabbc_1};

const GridChildCells* const childCells1aabd0_46[] = {&covers1a8648, &covers1a871c, &covers1a87f0, &covers1a88c4, &covers1a8998, &covers1a8a6c, &covers1a8b40, &covers1a8c14, &covers1a8ce8, &covers1a8dbc, &covers1a8e90, &covers1a8f64, &covers1a9038, &covers1a910c, &covers1a91e0, &covers1a92b4, &covers1a9388, &covers1a945c, &covers1a9530, &covers1a9604, &covers1a96d8, &covers1a97ac, &covers1a9880, &covers1a9954, &covers1a9a28, &covers1a9afc, &covers1a9bd0, &covers1a9ca4, &covers1a9d78, &covers1a9e4c, &covers1a9f20, &covers1a9ff4, &covers1aa0c8, &covers1aa19c, &covers1aa270, &covers1aa344, &covers1aa418, &covers1aa4f4, &covers1aa5c8, &covers1aa6ac, &covers1aa798, &covers1aa874, &covers1aa948, &covers1aaa1c, &covers1aaaf0, &covers1aabc4};

FrameData frameData1a84f4 = {colour::kHighlightEnd, colour::kHighlightStart, 0x21, 0, 0, 0, 0};

ControlDescription d1a8510 = {{6, 0x44e, 0, 0, 0, 0, 0, 0x100},
    &frameData1a84f4, Size(sizeof(frameData1a84f4)), nullptr, 0};

GridData gridData1aad40 = {{46, items1aac88_46}, 11, 5, childCells1aabd0_46, &d1a8510, 1};

ControlDescription d1aad5c = {{7, 0x64, 0, 10, 70, 440, 152, 0},
    &gridData1aad40, Size(sizeof(gridData1aad40)), nullptr, 0};

FontDescription font1a7970 = {0xe, 1, 0x4e27, colour::kText, 0, 1, 1, 2, 0};

TextData textData1aad8c = {0x4b, &font1a7970};

ControlDescription d1aad94 = {{1, 0x66, 0, 0, 30, 153, 25, 0},
    &textData1aad8c, Size(sizeof(textData1aad8c)), nullptr, 0};

FontDescription font1a7994 = {0xb, 1, 0x4e27, colour::kText, 0, 1, 1, 0, 0};

TextData textData1aadc4 = {0, &font1a7994};

ControlDescription d1aadcc = {{1, 0x65, 0, 168, 32, 246, 25, 0},
    &textData1aadc4, Size(sizeof(textData1aadc4)), nullptr, 0};

FrameData frameData1aadfc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aae18 = {{6, 0, 0, 164, 28, 252, 25, 0},
    &frameData1aadfc, Size(sizeof(frameData1aadfc)), nullptr, 0};

const void* items1aae48_4[] = {&d1aad5c, &d1aad94, &d1aadcc, &d1aae18};

ControlList controlList1aae58 = {4, items1aae48_4};

}  // namespace

extern "C" ControlDescription g_keyboardDescription[1] = {
    {{0, 0, 0x69, 75, 139, 429, 225, 0},
     &controlList1aae58, Size(sizeof(controlList1aae58)), nullptr, 0}};

namespace {

FontDescription font1a7a00 = {0xe, 1, 0x4e26, colour::kText, 0, 1, 1, 6, 0};

TextData textData1aaec8 = {0x7fa, &font1a7a00};

ControlDescription d1aaed0 = {{1, 1, 0, 0, 4, 85, 20, 0},
    &textData1aaec8, Size(sizeof(textData1aaec8)), nullptr, 0};

FrameData frameData1aaf00 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aaf1c = {{6, 3, 0, 0, 0, 85, 24, 0},
    &frameData1aaf00, Size(sizeof(frameData1aaf00)), nullptr, 0};

const void* items1aaf4c_2[] = {&d1aaed0, &d1aaf1c};

ControlList controlList1aaf54 = {2, items1aaf4c_2};

ControlDescription d1aaf5c = {{0, 0xbb9, 0, 0, 0, 85, 24, 0},
    &controlList1aaf54, Size(sizeof(controlList1aaf54)), nullptr, 0};

const void* items1ab06c_1[] = {&d1aaf5c};

const GridCell cells1c4da8_1[] = {{0, 0}};

const GridChildCells covers1aaf8c = {1, cells1c4da8_1};

const GridChildCells* const childCells1ab068_1[] = {&covers1aaf8c};

GridData gridData1ab070 = {{1, items1ab06c_1}, 1, 1, childCells1ab068_1, &d1a8510, 0};

ControlDescription d1ab08c = {{7, 0x3e9, 0, 177, 180, 110, 80, 0},
    &gridData1ab070, Size(sizeof(gridData1ab070)), nullptr, 0};

FontDescription font1a79b8 = {0xe, 1, 0x4e25, colour::kText, 0, 1, 1, 0, 0};

TextData textData1aae90 = {0x52, &font1a79b8};

ControlDescription d1aae98 = {{1, 0x3e8, 0, 20, 30, 409, 140, 0},
    &textData1aae90, Size(sizeof(textData1aae90)), nullptr, 0};

const void* items1ab0bc_2[] = {&d1ab08c, &d1aae98};

ControlList controlList1ab0c4 = {2, items1ab0bc_2};

}  // namespace

extern "C" ControlDescription g_messageDescription[1] = {
    {{0, 0, 0x6c, 75, 139, 429, 225, 0},
     &controlList1ab0c4, Size(sizeof(controlList1ab0c4)), nullptr, 0}};

namespace {

TextData textData1aaf94 = {0x7fb, &font1a7a00};

ControlDescription d1aaf9c = {{1, 1, 0, 0, 4, 85, 20, 0},
    &textData1aaf94, Size(sizeof(textData1aaf94)), nullptr, 0};

FrameData frameData1aafcc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aafe8 = {{6, 3, 0, 0, 0, 85, 24, 0},
    &frameData1aafcc, Size(sizeof(frameData1aafcc)), nullptr, 0};

const void* items1ab018_2[] = {&d1aaf9c, &d1aafe8};

ControlList controlList1ab020 = {2, items1ab018_2};

ControlDescription d1ab028 = {{0, 0xbba, 0, 100, 0, 85, 24, 0},
    &controlList1ab020, Size(sizeof(controlList1ab020)), nullptr, 0};

const void* items1ab104_2[] = {&d1aaf5c, &d1ab028};

const GridCell cells1ab058_1[] = {{1, 0}};

const GridChildCells covers1ab060 = {1, cells1ab058_1};

const GridChildCells* const childCells1ab0fc_2[] = {&covers1aaf8c, &covers1ab060};

GridData gridData1ab10c = {{2, items1ab104_2}, 2, 1, childCells1ab0fc_2, &d1a8510, 0};

ControlDescription d1ab128 = {{7, 0x3e9, 0, 130, 150, 200, 80, 0},
    &gridData1ab10c, Size(sizeof(gridData1ab10c)), nullptr, 0};

const void* items1ab158_2[] = {&d1ab128, &d1aae98};

ControlList controlList1ab160 = {2, items1ab158_2};

}  // namespace

extern "C" ControlDescription g_confirmDescription[1] = {
    {{0, 0, 0x6c, 75, 139, 429, 225, 0},
     &controlList1ab160, Size(sizeof(controlList1ab160)), nullptr, 0}};

namespace {

TextData textData1ab470 = {0x52, &font1a79b8};

ControlDescription d1ab478 = {{1, 0x3e8, 0, 20, 30, 400, 80, 0},
    &textData1ab470, Size(sizeof(textData1ab470)), nullptr, 0};

TextData textData1ab4a8 = {0x11b8, &font1a79b8};

ControlDescription d1ab4b0 = {{1, 0, 0, 20, 60, 350, 80, 0},
    &textData1ab4a8, Size(sizeof(textData1ab4a8)), nullptr, 0};

TextData textData1ab338 = {0x11b5, &font1a7a00};

ControlDescription d1ab340 = {{1, 1, 0, 0, 4, 90, 20, 0},
    &textData1ab338, Size(sizeof(textData1ab338)), nullptr, 0};

FrameData frameData1ab370 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab38c = {{6, 3, 0, 0, 0, 90, 24, 0},
    &frameData1ab370, Size(sizeof(frameData1ab370)), nullptr, 0};

const void* items1ab3bc_2[] = {&d1ab340, &d1ab38c};

ControlList controlList1ab3c4 = {2, items1ab3bc_2};

ControlDescription d1ab3cc = {{0, 1, 0, 220, 0, 90, 24, 0},
    &controlList1ab3c4, Size(sizeof(controlList1ab3c4)), nullptr, 0};

TextData textData1ab264 = {0x11b6, &font1a7a00};

ControlDescription d1ab26c = {{1, 1, 0, 0, 4, 90, 20, 0},
    &textData1ab264, Size(sizeof(textData1ab264)), nullptr, 0};

FrameData frameData1ab29c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab2b8 = {{6, 3, 0, 0, 0, 90, 24, 0},
    &frameData1ab29c, Size(sizeof(frameData1ab29c)), nullptr, 0};

const void* items1ab2e8_2[] = {&d1ab26c, &d1ab2b8};

ControlList controlList1ab2f0 = {2, items1ab2e8_2};

ControlDescription d1ab2f8 = {{0, 2, 0, 110, 0, 90, 24, 0},
    &controlList1ab2f0, Size(sizeof(controlList1ab2f0)), nullptr, 0};

TextData textData1ab198 = {0x11b7, &font1a7a00};

ControlDescription d1ab1a0 = {{1, 1, 0, 0, 4, 90, 20, 0},
    &textData1ab198, Size(sizeof(textData1ab198)), nullptr, 0};

FrameData frameData1ab1d0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab1ec = {{6, 3, 0, 0, 0, 90, 24, 0},
    &frameData1ab1d0, Size(sizeof(frameData1ab1d0)), nullptr, 0};

const void* items1ab21c_2[] = {&d1ab1a0, &d1ab1ec};

ControlList controlList1ab224 = {2, items1ab21c_2};

ControlDescription d1ab22c = {{0, 3, 0, 0, 0, 90, 24, 0},
    &controlList1ab224, Size(sizeof(controlList1ab224)), nullptr, 0};

const void* items1ab418_3[] = {&d1ab3cc, &d1ab2f8, &d1ab22c};

const GridCell cells1ab3fc_1[] = {{2, 0}};

const GridChildCells covers1ab404 = {1, cells1ab3fc_1};

const GridCell cells1ab328_1[] = {{1, 0}};

const GridChildCells covers1ab330 = {1, cells1ab328_1};

const GridCell cells1c4db0_1[] = {{0, 0}};

const GridChildCells covers1ab25c = {1, cells1c4db0_1};

const GridChildCells* const childCells1ab40c_3[] = {&covers1ab404, &covers1ab330, &covers1ab25c};

GridData gridData1ab424 = {{3, items1ab418_3}, 3, 1, childCells1ab40c_3, &d1a8510, 0};

ControlDescription d1ab440 = {{7, 0x3e9, 0, 50, 150, 350, 80, 0},
    &gridData1ab424, Size(sizeof(gridData1ab424)), nullptr, 0};

const void* items1ab4e0_3[] = {&d1ab478, &d1ab4b0, &d1ab440};

ControlList controlList1ab4ec = {3, items1ab4e0_3};

}  // namespace

extern "C" ControlDescription g_accountActions[1] = {
    {{0, 0, 0x75, 75, 139, 429, 225, 0},
     &controlList1ab4ec, Size(sizeof(controlList1ab4ec)), nullptr, 0}};

namespace {

TextData textData1abbbc = {0x52, &font1a79b8};

ControlDescription d1abbc4 = {{1, 0x3e8, 0, 20, 15, 400, 60, 0},
    &textData1abbbc, Size(sizeof(textData1abbbc)), nullptr, 0};

FontDescription font1a7a48 = {0xe, 1, 0x4e27, colour::kText, 0, 1, 1, 6, 0};

TextData textData1ab524 = {0x11c6, &font1a7a48};

ControlDescription d1ab52c = {{1, 1, 0, 0, 3, 400, 19, 0},
    &textData1ab524, Size(sizeof(textData1ab524)), nullptr, 0};

FrameData frameData1ab55c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab578 = {{6, 3, 0, 0, 0, 400, 22, 0},
    &frameData1ab55c, Size(sizeof(frameData1ab55c)), nullptr, 0};

const void* items1ab5a8_2[] = {&d1ab52c, &d1ab578};

ControlList controlList1ab5b0 = {2, items1ab5a8_2};

ControlDescription d1ab5b8 = {{0, 0x11c6, 0, 0, 0, 400, 22, 0},
    &controlList1ab5b0, Size(sizeof(controlList1ab5b0)), nullptr, 0};

FontDescription font1a7a24 = {0xe, 1, 0x4e27, colour::kText, 0, 1, 1, 2, 0};

TextData textData1ab5f0 = {0x11c7, &font1a7a24};

ControlDescription d1ab5f8 = {{1, 1, 0, 0, 3, 160, 19, 0},
    &textData1ab5f0, Size(sizeof(textData1ab5f0)), nullptr, 0};

FontDescription font1a7a6c = {0xe, 1, 0x4e27, colour::kText, 0, 1, 1, 0, 0};

TextData textData1ab628 = {3, &font1a7a6c};

ControlDescription d1ab630 = {{1, 2, 0, 165, 3, 235, 19, 0},
    &textData1ab628, Size(sizeof(textData1ab628)), nullptr, 0};

FrameData frameData1ab660 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab67c = {{6, 3, 0, 0, 0, 400, 22, 0},
    &frameData1ab660, Size(sizeof(frameData1ab660)), nullptr, 0};

const void* items1ab6ac_3[] = {&d1ab5f8, &d1ab630, &d1ab67c};

ControlList controlList1ab6b8 = {3, items1ab6ac_3};

ControlDescription d1ab6c0 = {{0, 0x11c7, 0, 0, 26, 400, 22, 0},
    &controlList1ab6b8, Size(sizeof(controlList1ab6b8)), nullptr, 0};

TextData textData1ab700 = {0x11c8, &font1a7a24};

ControlDescription d1ab708 = {{1, 1, 0, 0, 3, 160, 19, 0},
    &textData1ab700, Size(sizeof(textData1ab700)), nullptr, 0};

TextData textData1ab738 = {3, &font1a7a6c};

ControlDescription d1ab740 = {{1, 2, 0, 165, 3, 235, 19, 0},
    &textData1ab738, Size(sizeof(textData1ab738)), nullptr, 0};

FrameData frameData1ab770 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab78c = {{6, 3, 0, 0, 0, 400, 22, 0},
    &frameData1ab770, Size(sizeof(frameData1ab770)), nullptr, 0};

const void* items1ab7bc_3[] = {&d1ab708, &d1ab740, &d1ab78c};

ControlList controlList1ab7c8 = {3, items1ab7bc_3};

ControlDescription d1ab7d0 = {{0, 0x11c8, 0, 0, 52, 400, 22, 0},
    &controlList1ab7c8, Size(sizeof(controlList1ab7c8)), nullptr, 0};

TextData textData1ab810 = {0x11c9, &font1a7a24};

ControlDescription d1ab818 = {{1, 1, 0, 0, 3, 160, 19, 0},
    &textData1ab810, Size(sizeof(textData1ab810)), nullptr, 0};

TextData textData1ab848 = {3, &font1a7a6c};

ControlDescription d1ab850 = {{1, 2, 0, 165, 3, 235, 19, 0},
    &textData1ab848, Size(sizeof(textData1ab848)), nullptr, 0};

FrameData frameData1ab880 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab89c = {{6, 3, 0, 0, 0, 400, 22, 0},
    &frameData1ab880, Size(sizeof(frameData1ab880)), nullptr, 0};

const void* items1ab8cc_3[] = {&d1ab818, &d1ab850, &d1ab89c};

ControlList controlList1ab8d8 = {3, items1ab8cc_3};

ControlDescription d1ab8e0 = {{0, 0x11c9, 0, 0, 78, 400, 22, 0},
    &controlList1ab8d8, Size(sizeof(controlList1ab8d8)), nullptr, 0};

TextData textData1ab920 = {0x11ca, &font1a7a24};

ControlDescription d1ab928 = {{1, 1, 0, 0, 3, 160, 19, 0},
    &textData1ab920, Size(sizeof(textData1ab920)), nullptr, 0};

TextData textData1ab958 = {3, &font1a7a6c};

ControlDescription d1ab960 = {{1, 2, 0, 165, 3, 235, 19, 0},
    &textData1ab958, Size(sizeof(textData1ab958)), nullptr, 0};

FrameData frameData1ab990 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ab9ac = {{6, 3, 0, 0, 0, 400, 22, 0},
    &frameData1ab990, Size(sizeof(frameData1ab990)), nullptr, 0};

const void* items1ab9dc_3[] = {&d1ab928, &d1ab960, &d1ab9ac};

ControlList controlList1ab9e8 = {3, items1ab9dc_3};

ControlDescription d1ab9f0 = {{0, 0x11ca, 0, 0, 104, 400, 22, 0},
    &controlList1ab9e8, Size(sizeof(controlList1ab9e8)), nullptr, 0};

TextData textData1aba30 = {0x11cb, &font1a7a24};

ControlDescription d1aba38 = {{1, 1, 0, 0, 3, 160, 19, 0},
    &textData1aba30, Size(sizeof(textData1aba30)), nullptr, 0};

TextData textData1aba68 = {3, &font1a7a6c};

ControlDescription d1aba70 = {{1, 2, 0, 165, 3, 235, 19, 0},
    &textData1aba68, Size(sizeof(textData1aba68)), nullptr, 0};

FrameData frameData1abaa0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ababc = {{6, 3, 0, 0, 0, 400, 22, 0},
    &frameData1abaa0, Size(sizeof(frameData1abaa0)), nullptr, 0};

const void* items1abaec_3[] = {&d1aba38, &d1aba70, &d1ababc};

ControlList controlList1abaf8 = {3, items1abaec_3};

ControlDescription d1abb00 = {{0, 0x11cb, 0, 0, 130, 400, 22, 0},
    &controlList1abaf8, Size(sizeof(controlList1abaf8)), nullptr, 0};

const void* items1abb58_6[] = {&d1ab5b8, &d1ab6c0, &d1ab7d0, &d1ab8e0, &d1ab9f0, &d1abb00};

const GridCell cells1c4db8_1[] = {{0, 0}};

const GridChildCells covers1ab5e8 = {1, cells1c4db8_1};

const GridCell cells1ab6f0_1[] = {{0, 1}};

const GridChildCells covers1ab6f8 = {1, cells1ab6f0_1};

const GridCell cells1ab800_1[] = {{0, 2}};

const GridChildCells covers1ab808 = {1, cells1ab800_1};

const GridCell cells1ab910_1[] = {{0, 3}};

const GridChildCells covers1ab918 = {1, cells1ab910_1};

const GridCell cells1aba20_1[] = {{0, 4}};

const GridChildCells covers1aba28 = {1, cells1aba20_1};

const GridCell cells1abb30_1[] = {{0, 5}};

const GridChildCells covers1abb38 = {1, cells1abb30_1};

const GridChildCells* const childCells1abb40_6[] = {&covers1ab5e8, &covers1ab6f8, &covers1ab808, &covers1ab918, &covers1aba28, &covers1abb38};

GridData gridData1abb70 = {{6, items1abb58_6}, 1, 7, childCells1abb40_6, &d1a8510, 0};

ControlDescription d1abb8c = {{7, 0x3e9, 0, 15, 65, 430, 182, 0},
    &gridData1abb70, Size(sizeof(gridData1abb70)), nullptr, 0};

const void* items1abbf4_2[] = {&d1abbc4, &d1abb8c};

ControlList controlList1abbfc = {2, items1abbf4_2};

}  // namespace

extern "C" ControlDescription g_statusDescription[1] = {
    {{0, 0, 0x71, 75, 139, 429, 225, 0},
     &controlList1abbfc, Size(sizeof(controlList1abbfc)), nullptr, 0}};

namespace {

TextData textData1abc34 = {0x32c8, &font1a7a48};

ControlDescription d1abc3c = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1abc34, Size(sizeof(textData1abc34)), nullptr, 0};

FrameData frameData1abc6c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1abc88 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1abc6c, Size(sizeof(frameData1abc6c)), nullptr, 0};

const void* items1abcb8_2[] = {&d1abc3c, &d1abc88};

ControlList controlList1abcc0 = {2, items1abcb8_2};

ControlDescription d1abcc8 = {{0, 0x32c8, 0, 0, 0, 120, 28, 0},
    &controlList1abcc0, Size(sizeof(controlList1abcc0)), nullptr, 0};

TextData textData1abd00 = {0x32c9, &font1a7a48};

ControlDescription d1abd08 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1abd00, Size(sizeof(textData1abd00)), nullptr, 0};

FrameData frameData1abd38 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1abd54 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1abd38, Size(sizeof(frameData1abd38)), nullptr, 0};

const void* items1abd84_2[] = {&d1abd08, &d1abd54};

ControlList controlList1abd8c = {2, items1abd84_2};

ControlDescription d1abd94 = {{0, 0x32c9, 0, 140, 0, 120, 28, 0},
    &controlList1abd8c, Size(sizeof(controlList1abd8c)), nullptr, 0};

const void* items1abddc_2[] = {&d1abcc8, &d1abd94};

const GridCell cells1c4dc0_1[] = {{0, 0}};

const GridChildCells covers1abcf8 = {1, cells1c4dc0_1};

const GridCell cells1abdc4_1[] = {{1, 0}};

const GridChildCells covers1abdcc = {1, cells1abdc4_1};

const GridChildCells* const childCells1abdd4_2[] = {&covers1abcf8, &covers1abdcc};

GridData gridData1abde4 = {{2, items1abddc_2}, 2, 1, childCells1abdd4_2, &d1a8510, 0};

ControlDescription d1abe00 = {{7, 0x3e9, 0, 80, 150, 300, 80, 0},
    &gridData1abde4, Size(sizeof(gridData1abde4)), nullptr, 0};

const void* items1abe30_2[] = {&d1abe00, &d1aae98};

ControlList controlList1abe38 = {2, items1abe30_2};

}  // namespace

extern "C" ControlDescription g_statusChoices[1] = {
    {{0, 0, 0x6c, 75, 139, 429, 225, 0},
     &controlList1abe38, Size(sizeof(controlList1abe38)), nullptr, 0}};

namespace {

TextData textData1abe70 = {0x32ca, &font1a7a48};

ControlDescription d1abe78 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1abe70, Size(sizeof(textData1abe70)), nullptr, 0};

FrameData frameData1abea8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1abec4 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1abea8, Size(sizeof(frameData1abea8)), nullptr, 0};

const void* items1abef4_2[] = {&d1abe78, &d1abec4};

ControlList controlList1abefc = {2, items1abef4_2};

ControlDescription d1abf04 = {{0, 0x32ca, 0, 0, 0, 120, 28, 0},
    &controlList1abefc, Size(sizeof(controlList1abefc)), nullptr, 0};

TextData textData1abf3c = {0x32cb, &font1a7a48};

ControlDescription d1abf44 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1abf3c, Size(sizeof(textData1abf3c)), nullptr, 0};

FrameData frameData1abf74 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1abf90 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1abf74, Size(sizeof(frameData1abf74)), nullptr, 0};

const void* items1abfc0_2[] = {&d1abf44, &d1abf90};

ControlList controlList1abfc8 = {2, items1abfc0_2};

ControlDescription d1abfd0 = {{0, 0x32cb, 0, 140, 0, 120, 28, 0},
    &controlList1abfc8, Size(sizeof(controlList1abfc8)), nullptr, 0};

const void* items1ac018_2[] = {&d1abf04, &d1abfd0};

const GridCell cells1c4dc8_1[] = {{0, 0}};

const GridChildCells covers1abf34 = {1, cells1c4dc8_1};

const GridCell cells1ac000_1[] = {{1, 0}};

const GridChildCells covers1ac008 = {1, cells1ac000_1};

const GridChildCells* const childCells1ac010_2[] = {&covers1abf34, &covers1ac008};

GridData gridData1ac020 = {{2, items1ac018_2}, 2, 1, childCells1ac010_2, &d1a8510, 0};

ControlDescription d1ac03c = {{7, 0x3e9, 0, 80, 150, 300, 80, 0},
    &gridData1ac020, Size(sizeof(gridData1ac020)), nullptr, 0};

const void* items1ac06c_2[] = {&d1ac03c, &d1aae98};

ControlList controlList1ac074 = {2, items1ac06c_2};

}  // namespace

extern "C" ControlDescription g_holdChoices[1] = {
    {{0, 0, 0x6c, 75, 139, 429, 225, 0},
     &controlList1ac074, Size(sizeof(controlList1ac074)), nullptr, 0}};

namespace {

TextData textData1ac0ac = {0x32cc, &font1a7a48};

ControlDescription d1ac0b4 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1ac0ac, Size(sizeof(textData1ac0ac)), nullptr, 0};

FrameData frameData1ac0e4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac100 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1ac0e4, Size(sizeof(frameData1ac0e4)), nullptr, 0};

const void* items1ac130_2[] = {&d1ac0b4, &d1ac100};

ControlList controlList1ac138 = {2, items1ac130_2};

ControlDescription d1ac140 = {{0, 0x32cc, 0, 0, 0, 120, 28, 0},
    &controlList1ac138, Size(sizeof(controlList1ac138)), nullptr, 0};

TextData textData1ac178 = {0x32cd, &font1a7a48};

ControlDescription d1ac180 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1ac178, Size(sizeof(textData1ac178)), nullptr, 0};

FrameData frameData1ac1b0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac1cc = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1ac1b0, Size(sizeof(frameData1ac1b0)), nullptr, 0};

const void* items1ac1fc_2[] = {&d1ac180, &d1ac1cc};

ControlList controlList1ac204 = {2, items1ac1fc_2};

ControlDescription d1ac20c = {{0, 0x32cd, 0, 140, 0, 120, 28, 0},
    &controlList1ac204, Size(sizeof(controlList1ac204)), nullptr, 0};

TextData textData1ac24c = {0x32ce, &font1a7a48};

ControlDescription d1ac254 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1ac24c, Size(sizeof(textData1ac24c)), nullptr, 0};

FrameData frameData1ac284 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac2a0 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1ac284, Size(sizeof(frameData1ac284)), nullptr, 0};

const void* items1ac2d0_2[] = {&d1ac254, &d1ac2a0};

ControlList controlList1ac2d8 = {2, items1ac2d0_2};

ControlDescription d1ac2e0 = {{0, 0x32ce, 0, 0, 32, 120, 28, 0},
    &controlList1ac2d8, Size(sizeof(controlList1ac2d8)), nullptr, 0};

TextData textData1ac320 = {0x32cf, &font1a7a48};

ControlDescription d1ac328 = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1ac320, Size(sizeof(textData1ac320)), nullptr, 0};

FrameData frameData1ac358 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac374 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1ac358, Size(sizeof(frameData1ac358)), nullptr, 0};

const void* items1ac3a4_2[] = {&d1ac328, &d1ac374};

ControlList controlList1ac3ac = {2, items1ac3a4_2};

ControlDescription d1ac3b4 = {{0, 0x32cf, 0, 140, 32, 120, 28, 0},
    &controlList1ac3ac, Size(sizeof(controlList1ac3ac)), nullptr, 0};

TextData textData1ac3f4 = {0x32d0, &font1a7a48};

ControlDescription d1ac3fc = {{1, 1, 0, 0, 3, 120, 24, 0},
    &textData1ac3f4, Size(sizeof(textData1ac3f4)), nullptr, 0};

FrameData frameData1ac42c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac448 = {{6, 3, 0, 0, 0, 120, 28, 0},
    &frameData1ac42c, Size(sizeof(frameData1ac42c)), nullptr, 0};

const void* items1ac478_2[] = {&d1ac3fc, &d1ac448};

ControlList controlList1ac480 = {2, items1ac478_2};

ControlDescription d1ac488 = {{0, 0x32d0, 0, 0, 64, 120, 28, 0},
    &controlList1ac480, Size(sizeof(controlList1ac480)), nullptr, 0};

const void* items1ac4dc_5[] = {&d1ac140, &d1ac20c, &d1ac2e0, &d1ac3b4, &d1ac488};

const GridCell cells1c4dd0_1[] = {{0, 0}};

const GridChildCells covers1ac170 = {1, cells1c4dd0_1};

const GridCell cells1ac23c_1[] = {{1, 0}};

const GridChildCells covers1ac244 = {1, cells1ac23c_1};

const GridCell cells1ac310_1[] = {{0, 1}};

const GridChildCells covers1ac318 = {1, cells1ac310_1};

const GridCell cells1ac3e4_1[] = {{1, 1}};

const GridChildCells covers1ac3ec = {1, cells1ac3e4_1};

const GridCell cells1ac4b8_1[] = {{0, 2}};

const GridChildCells covers1ac4c0 = {1, cells1ac4b8_1};

const GridChildCells* const childCells1ac4c8_5[] = {&covers1ac170, &covers1ac244, &covers1ac318, &covers1ac3ec, &covers1ac4c0};

GridData gridData1ac4f0 = {{5, items1ac4dc_5}, 2, 3, childCells1ac4c8_5, &d1a8510, 0};

ControlDescription d1ac50c = {{7, 0x3e9, 0, 80, 120, 300, 120, 0},
    &gridData1ac4f0, Size(sizeof(gridData1ac4f0)), nullptr, 0};

const void* items1ac53c_2[] = {&d1ac50c, &d1aae98};

ControlList controlList1ac544 = {2, items1ac53c_2};

}  // namespace

extern "C" ControlDescription g_billingChoices[1] = {
    {{0, 0, 0x6c, 75, 139, 429, 225, 0},
     &controlList1ac544, Size(sizeof(controlList1ac544)), nullptr, 0}};

namespace {

TextData textData1acd84 = {0x129a, &font1a79b8};

ControlDescription d1acd8c = {{1, 0x3e8, 0, 20, 20, 350, 30, 0},
    &textData1acd84, Size(sizeof(textData1acd84)), nullptr, 0};

TextData textData1ac57c = {0x125d, &font1a7a00};

ControlDescription d1ac584 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1ac57c, Size(sizeof(textData1ac57c)), nullptr, 0};

FrameData frameData1ac5b4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac5d0 = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1ac5b4, Size(sizeof(frameData1ac5b4)), nullptr, 0};

const void* items1ac600_2[] = {&d1ac584, &d1ac5d0};

ControlList controlList1ac608 = {2, items1ac600_2};

ControlDescription d1ac610 = {{0, 0x125d, 0, 20, 0, 180, 26, 0},
    &controlList1ac608, Size(sizeof(controlList1ac608)), nullptr, 0};

TextData textData1ac648 = {0x125e, &font1a7a00};

ControlDescription d1ac650 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1ac648, Size(sizeof(textData1ac648)), nullptr, 0};

FrameData frameData1ac680 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac69c = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1ac680, Size(sizeof(frameData1ac680)), nullptr, 0};

const void* items1ac6cc_2[] = {&d1ac650, &d1ac69c};

ControlList controlList1ac6d4 = {2, items1ac6cc_2};

ControlDescription d1ac6dc = {{0, 0x125e, 0, 20, 32, 180, 26, 0},
    &controlList1ac6d4, Size(sizeof(controlList1ac6d4)), nullptr, 0};

TextData textData1ac71c = {0x125f, &font1a7a00};

ControlDescription d1ac724 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1ac71c, Size(sizeof(textData1ac71c)), nullptr, 0};

FrameData frameData1ac754 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac770 = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1ac754, Size(sizeof(frameData1ac754)), nullptr, 0};

const void* items1ac7a0_2[] = {&d1ac724, &d1ac770};

ControlList controlList1ac7a8 = {2, items1ac7a0_2};

ControlDescription d1ac7b0 = {{0, 0x125f, 0, 230, 0, 180, 26, 0},
    &controlList1ac7a8, Size(sizeof(controlList1ac7a8)), nullptr, 0};

TextData textData1ac7f0 = {0x1260, &font1a7a00};

ControlDescription d1ac7f8 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1ac7f0, Size(sizeof(textData1ac7f0)), nullptr, 0};

FrameData frameData1ac828 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac844 = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1ac828, Size(sizeof(frameData1ac828)), nullptr, 0};

const void* items1ac874_2[] = {&d1ac7f8, &d1ac844};

ControlList controlList1ac87c = {2, items1ac874_2};

ControlDescription d1ac884 = {{0, 0x1260, 0, 230, 32, 180, 26, 0},
    &controlList1ac87c, Size(sizeof(controlList1ac87c)), nullptr, 0};

TextData textData1ac8c4 = {0x1261, &font1a7a00};

ControlDescription d1ac8cc = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1ac8c4, Size(sizeof(textData1ac8c4)), nullptr, 0};

FrameData frameData1ac8fc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac918 = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1ac8fc, Size(sizeof(frameData1ac8fc)), nullptr, 0};

const void* items1ac948_2[] = {&d1ac8cc, &d1ac918};

ControlList controlList1ac950 = {2, items1ac948_2};

ControlDescription d1ac958 = {{0, 0x1261, 0, 20, 74, 180, 26, 0},
    &controlList1ac950, Size(sizeof(controlList1ac950)), nullptr, 0};

TextData textData1ac998 = {0x1262, &font1a7a00};

ControlDescription d1ac9a0 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1ac998, Size(sizeof(textData1ac998)), nullptr, 0};

FrameData frameData1ac9d0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ac9ec = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1ac9d0, Size(sizeof(frameData1ac9d0)), nullptr, 0};

const void* items1aca1c_2[] = {&d1ac9a0, &d1ac9ec};

ControlList controlList1aca24 = {2, items1aca1c_2};

ControlDescription d1aca2c = {{0, 0x1262, 0, 20, 106, 180, 26, 0},
    &controlList1aca24, Size(sizeof(controlList1aca24)), nullptr, 0};

TextData textData1aca6c = {0x1263, &font1a7a00};

ControlDescription d1aca74 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1aca6c, Size(sizeof(textData1aca6c)), nullptr, 0};

FrameData frameData1acaa4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1acac0 = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1acaa4, Size(sizeof(frameData1acaa4)), nullptr, 0};

const void* items1acaf0_2[] = {&d1aca74, &d1acac0};

ControlList controlList1acaf8 = {2, items1acaf0_2};

ControlDescription d1acb00 = {{0, 0x1263, 0, 230, 74, 180, 26, 0},
    &controlList1acaf8, Size(sizeof(controlList1acaf8)), nullptr, 0};

TextData textData1acb40 = {0x1264, &font1a7a00};

ControlDescription d1acb48 = {{1, 1, 0, 0, 4, 180, 22, 0},
    &textData1acb40, Size(sizeof(textData1acb40)), nullptr, 0};

FrameData frameData1acb78 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1acb94 = {{6, 3, 0, 0, 0, 180, 26, 0},
    &frameData1acb78, Size(sizeof(frameData1acb78)), nullptr, 0};

const void* items1acbc4_2[] = {&d1acb48, &d1acb94};

ControlList controlList1acbcc = {2, items1acbc4_2};

ControlDescription d1acbd4 = {{0, 0x1264, 0, 230, 106, 180, 26, 0},
    &controlList1acbcc, Size(sizeof(controlList1acbcc)), nullptr, 0};

TextData textData1acc14 = {0x1265, &font1a7a90};

ControlDescription d1acc1c = {{1, 1, 0, 0, 4, 390, 22, 0},
    &textData1acc14, Size(sizeof(textData1acc14)), nullptr, 0};

FrameData frameData1acc4c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1acc68 = {{6, 3, 0, 0, 0, 390, 26, 0},
    &frameData1acc4c, Size(sizeof(frameData1acc4c)), nullptr, 0};

const void* items1acc98_2[] = {&d1acc1c, &d1acc68};

ControlList controlList1acca0 = {2, items1acc98_2};

ControlDescription d1acca8 = {{0, 0x1265, 0, 20, 146, 390, 26, 0},
    &controlList1acca0, Size(sizeof(controlList1acca0)), nullptr, 0};

const void* items1acd14_9[] = {&d1ac610, &d1ac6dc, &d1ac7b0, &d1ac884, &d1ac958, &d1aca2c, &d1acb00, &d1acbd4, &d1acca8};

const GridCell cells1c4dd8_1[] = {{0, 0}};

const GridChildCells covers1ac640 = {1, cells1c4dd8_1};

const GridCell cells1ac70c_1[] = {{0, 1}};

const GridChildCells covers1ac714 = {1, cells1ac70c_1};

const GridCell cells1ac7e0_1[] = {{1, 0}};

const GridChildCells covers1ac7e8 = {1, cells1ac7e0_1};

const GridCell cells1ac8b4_1[] = {{1, 1}};

const GridChildCells covers1ac8bc = {1, cells1ac8b4_1};

const GridCell cells1ac988_1[] = {{0, 2}};

const GridChildCells covers1ac990 = {1, cells1ac988_1};

const GridCell cells1aca5c_1[] = {{0, 3}};

const GridChildCells covers1aca64 = {1, cells1aca5c_1};

const GridCell cells1acb30_1[] = {{1, 2}};

const GridChildCells covers1acb38 = {1, cells1acb30_1};

const GridCell cells1acc04_1[] = {{1, 3}};

const GridChildCells covers1acc0c = {1, cells1acc04_1};

const GridCell cells1accd8_2[] = {{0, 4}, {1, 4}};

const GridChildCells covers1acce8 = {2, cells1accd8_2};

const GridChildCells* const childCells1accf0_9[] = {&covers1ac640, &covers1ac714, &covers1ac7e8, &covers1ac8bc, &covers1ac990, &covers1aca64, &covers1acb38, &covers1acc0c, &covers1acce8};

GridData gridData1acd38 = {{9, items1acd14_9}, 2, 5, childCells1accf0_9, &d1a8510, 0};

ControlDescription d1acd54 = {{7, 0x3e9, 0, 0, 50, 445, 190, 0},
    &gridData1acd38, Size(sizeof(gridData1acd38)), nullptr, 0};

const void* items1acdbc_2[] = {&d1acd8c, &d1acd54};

ControlList controlList1acdc4 = {2, items1acdbc_2};

}  // namespace

extern "C" ControlDescription g_emptyDescription[1] = {
    {{0, 0, 0x6f, 75, 139, 429, 225, 0},
     &controlList1acdc4, Size(sizeof(controlList1acdc4)), nullptr, 0}};

namespace {

TextData textData1ad1b0 = {0x52, &font1a79b8};

ControlDescription d1ad1b8 = {{1, 0x3e8, 0, 20, 20, 400, 85, 0},
    &textData1ad1b0, Size(sizeof(textData1ad1b0)), nullptr, 0};

TextData textData1acdfc = {0x1270, &font1a7a00};

ControlDescription d1ace04 = {{1, 1, 0, 0, 4, 140, 24, 0},
    &textData1acdfc, Size(sizeof(textData1acdfc)), nullptr, 0};

FrameData frameData1ace34 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ace50 = {{6, 3, 0, 0, 0, 140, 28, 0},
    &frameData1ace34, Size(sizeof(frameData1ace34)), nullptr, 0};

const void* items1ace80_2[] = {&d1ace04, &d1ace50};

ControlList controlList1ace88 = {2, items1ace80_2};

ControlDescription d1ace90 = {{0, 0x1270, 0, 0, 0, 140, 28, 0},
    &controlList1ace88, Size(sizeof(controlList1ace88)), nullptr, 0};

TextData textData1acec8 = {0x1271, &font1a7a00};

ControlDescription d1aced0 = {{1, 1, 0, 0, 4, 140, 24, 0},
    &textData1acec8, Size(sizeof(textData1acec8)), nullptr, 0};

FrameData frameData1acf00 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1acf1c = {{6, 3, 0, 0, 0, 140, 28, 0},
    &frameData1acf00, Size(sizeof(frameData1acf00)), nullptr, 0};

const void* items1acf4c_2[] = {&d1aced0, &d1acf1c};

ControlList controlList1acf54 = {2, items1acf4c_2};

ControlDescription d1acf5c = {{0, 0x1271, 0, 0, 34, 140, 28, 0},
    &controlList1acf54, Size(sizeof(controlList1acf54)), nullptr, 0};

TextData textData1acf9c = {0x1272, &font1a7a00};

ControlDescription d1acfa4 = {{1, 1, 0, 0, 4, 140, 24, 0},
    &textData1acf9c, Size(sizeof(textData1acf9c)), nullptr, 0};

FrameData frameData1acfd4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1acff0 = {{6, 3, 0, 0, 0, 140, 28, 0},
    &frameData1acfd4, Size(sizeof(frameData1acfd4)), nullptr, 0};

const void* items1ad020_2[] = {&d1acfa4, &d1acff0};

ControlList controlList1ad028 = {2, items1ad020_2};

ControlDescription d1ad030 = {{0, 0x1272, 0, 160, 0, 140, 28, 0},
    &controlList1ad028, Size(sizeof(controlList1ad028)), nullptr, 0};

TextData textData1ad070 = {0x1273, &font1a7a00};

ControlDescription d1ad078 = {{1, 1, 0, 0, 4, 140, 24, 0},
    &textData1ad070, Size(sizeof(textData1ad070)), nullptr, 0};

FrameData frameData1ad0a8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad0c4 = {{6, 3, 0, 0, 0, 140, 28, 0},
    &frameData1ad0a8, Size(sizeof(frameData1ad0a8)), nullptr, 0};

const void* items1ad0f4_2[] = {&d1ad078, &d1ad0c4};

ControlList controlList1ad0fc = {2, items1ad0f4_2};

ControlDescription d1ad104 = {{0, 0x1273, 0, 160, 34, 140, 28, 0},
    &controlList1ad0fc, Size(sizeof(controlList1ad0fc)), nullptr, 0};

const void* items1ad154_4[] = {&d1ace90, &d1acf5c, &d1ad030, &d1ad104};

const GridCell cells1c4de0_1[] = {{0, 0}};

const GridChildCells covers1acec0 = {1, cells1c4de0_1};

const GridCell cells1acf8c_1[] = {{0, 1}};

const GridChildCells covers1acf94 = {1, cells1acf8c_1};

const GridCell cells1ad060_1[] = {{1, 0}};

const GridChildCells covers1ad068 = {1, cells1ad060_1};

const GridCell cells1ad134_1[] = {{1, 1}};

const GridChildCells covers1ad13c = {1, cells1ad134_1};

const GridChildCells* const childCells1ad144_4[] = {&covers1acec0, &covers1acf94, &covers1ad068, &covers1ad13c};

GridData gridData1ad164 = {{4, items1ad154_4}, 2, 2, childCells1ad144_4, &d1a8510, 0};

ControlDescription d1ad180 = {{7, 0x3e9, 0, 55, 105, 300, 80, 0},
    &gridData1ad164, Size(sizeof(gridData1ad164)), nullptr, 0};

const void* items1ad1e8_2[] = {&d1ad1b8, &d1ad180};

ControlList controlList1ad1f0 = {2, items1ad1e8_2};

}  // namespace

extern "C" ControlDescription g_actionsDescription[1] = {
    {{0, 0, 0x70, 75, 139, 429, 225, 0},
     &controlList1ad1f0, Size(sizeof(controlList1ad1f0)), nullptr, 0}};

namespace {

TextData textData1ae488 = {3, &font1a79b8};

ControlDescription d1ae490 = {{1, 0x3e8, 0, 10, 10, 350, 30, 0},
    &textData1ae488, Size(sizeof(textData1ae488)), nullptr, 0};

TextData textData1ad228 = {0x2864, &font1a79b8};

ControlDescription d1ad230 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad228, Size(sizeof(textData1ad228)), nullptr, 0};

FrameData frameData1ad260 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad27c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad260, Size(sizeof(frameData1ad260)), nullptr, 0};

const void* items1ad2ac_2[] = {&d1ad230, &d1ad27c};

ControlList controlList1ad2b4 = {2, items1ad2ac_2};

ControlDescription d1ad2bc = {{0, 0x2864, 0, 0, 0, 300, 26, 0},
    &controlList1ad2b4, Size(sizeof(controlList1ad2b4)), nullptr, 0};

TextData textData1ad2ec = {0x27d8, &font1a79b8};

ControlDescription d1ad2f4 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad2ec, Size(sizeof(textData1ad2ec)), nullptr, 0};

FrameData frameData1ad324 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad340 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad324, Size(sizeof(frameData1ad324)), nullptr, 0};

const void* items1ad370_2[] = {&d1ad2f4, &d1ad340};

ControlList controlList1ad378 = {2, items1ad370_2};

ControlDescription d1ad380 = {{0, 0x27d8, 0, 0, 0, 300, 26, 0},
    &controlList1ad378, Size(sizeof(controlList1ad378)), nullptr, 0};

TextData textData1ad3b0 = {0x27e2, &font1a79b8};

ControlDescription d1ad3b8 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad3b0, Size(sizeof(textData1ad3b0)), nullptr, 0};

FrameData frameData1ad3e8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad404 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad3e8, Size(sizeof(frameData1ad3e8)), nullptr, 0};

const void* items1ad434_2[] = {&d1ad3b8, &d1ad404};

ControlList controlList1ad43c = {2, items1ad434_2};

ControlDescription d1ad444 = {{0, 0x27e2, 0, 0, 0, 300, 26, 0},
    &controlList1ad43c, Size(sizeof(controlList1ad43c)), nullptr, 0};

TextData textData1ad474 = {0x27ec, &font1a79b8};

ControlDescription d1ad47c = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad474, Size(sizeof(textData1ad474)), nullptr, 0};

FrameData frameData1ad4ac = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad4c8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad4ac, Size(sizeof(frameData1ad4ac)), nullptr, 0};

const void* items1ad4f8_2[] = {&d1ad47c, &d1ad4c8};

ControlList controlList1ad500 = {2, items1ad4f8_2};

ControlDescription d1ad508 = {{0, 0x27ec, 0, 0, 0, 300, 26, 0},
    &controlList1ad500, Size(sizeof(controlList1ad500)), nullptr, 0};

TextData textData1ad538 = {0x27f6, &font1a79b8};

ControlDescription d1ad540 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad538, Size(sizeof(textData1ad538)), nullptr, 0};

FrameData frameData1ad570 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad58c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad570, Size(sizeof(frameData1ad570)), nullptr, 0};

const void* items1ad5bc_2[] = {&d1ad540, &d1ad58c};

ControlList controlList1ad5c4 = {2, items1ad5bc_2};

ControlDescription d1ad5cc = {{0, 0x27f6, 0, 0, 0, 300, 26, 0},
    &controlList1ad5c4, Size(sizeof(controlList1ad5c4)), nullptr, 0};

TextData textData1ad5fc = {0x2800, &font1a79b8};

ControlDescription d1ad604 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad5fc, Size(sizeof(textData1ad5fc)), nullptr, 0};

FrameData frameData1ad634 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad650 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad634, Size(sizeof(frameData1ad634)), nullptr, 0};

const void* items1ad680_2[] = {&d1ad604, &d1ad650};

ControlList controlList1ad688 = {2, items1ad680_2};

ControlDescription d1ad690 = {{0, 0x2800, 0, 0, 0, 300, 26, 0},
    &controlList1ad688, Size(sizeof(controlList1ad688)), nullptr, 0};

TextData textData1ad6c0 = {0x280a, &font1a79b8};

ControlDescription d1ad6c8 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad6c0, Size(sizeof(textData1ad6c0)), nullptr, 0};

FrameData frameData1ad6f8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad714 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad6f8, Size(sizeof(frameData1ad6f8)), nullptr, 0};

const void* items1ad744_2[] = {&d1ad6c8, &d1ad714};

ControlList controlList1ad74c = {2, items1ad744_2};

ControlDescription d1ad754 = {{0, 0x280a, 0, 0, 0, 300, 26, 0},
    &controlList1ad74c, Size(sizeof(controlList1ad74c)), nullptr, 0};

TextData textData1ad784 = {0x2814, &font1a79b8};

ControlDescription d1ad78c = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad784, Size(sizeof(textData1ad784)), nullptr, 0};

FrameData frameData1ad7bc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad7d8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad7bc, Size(sizeof(frameData1ad7bc)), nullptr, 0};

const void* items1ad808_2[] = {&d1ad78c, &d1ad7d8};

ControlList controlList1ad810 = {2, items1ad808_2};

ControlDescription d1ad818 = {{0, 0x2814, 0, 0, 0, 300, 26, 0},
    &controlList1ad810, Size(sizeof(controlList1ad810)), nullptr, 0};

TextData textData1ad848 = {0x2896, &font1a79b8};

ControlDescription d1ad850 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad848, Size(sizeof(textData1ad848)), nullptr, 0};

FrameData frameData1ad880 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad89c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad880, Size(sizeof(frameData1ad880)), nullptr, 0};

const void* items1ad8cc_2[] = {&d1ad850, &d1ad89c};

ControlList controlList1ad8d4 = {2, items1ad8cc_2};

ControlDescription d1ad8dc = {{0, 0x2896, 0, 0, 0, 300, 26, 0},
    &controlList1ad8d4, Size(sizeof(controlList1ad8d4)), nullptr, 0};

TextData textData1ad90c = {0x286e, &font1a79b8};

ControlDescription d1ad914 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad90c, Size(sizeof(textData1ad90c)), nullptr, 0};

FrameData frameData1ad944 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ad960 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ad944, Size(sizeof(frameData1ad944)), nullptr, 0};

const void* items1ad990_2[] = {&d1ad914, &d1ad960};

ControlList controlList1ad998 = {2, items1ad990_2};

ControlDescription d1ad9a0 = {{0, 0x286e, 0, 0, 0, 300, 26, 0},
    &controlList1ad998, Size(sizeof(controlList1ad998)), nullptr, 0};

TextData textData1ad9d0 = {0x281e, &font1a79b8};

ControlDescription d1ad9d8 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ad9d0, Size(sizeof(textData1ad9d0)), nullptr, 0};

FrameData frameData1ada08 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ada24 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ada08, Size(sizeof(frameData1ada08)), nullptr, 0};

const void* items1ada54_2[] = {&d1ad9d8, &d1ada24};

ControlList controlList1ada5c = {2, items1ada54_2};

ControlDescription d1ada64 = {{0, 0x281e, 0, 0, 0, 300, 26, 0},
    &controlList1ada5c, Size(sizeof(controlList1ada5c)), nullptr, 0};

TextData textData1ada94 = {0x2828, &font1a79b8};

ControlDescription d1ada9c = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ada94, Size(sizeof(textData1ada94)), nullptr, 0};

FrameData frameData1adacc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1adae8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1adacc, Size(sizeof(frameData1adacc)), nullptr, 0};

const void* items1adb18_2[] = {&d1ada9c, &d1adae8};

ControlList controlList1adb20 = {2, items1adb18_2};

ControlDescription d1adb28 = {{0, 0x2828, 0, 0, 0, 300, 26, 0},
    &controlList1adb20, Size(sizeof(controlList1adb20)), nullptr, 0};

TextData textData1adb58 = {0x2878, &font1a79b8};

ControlDescription d1adb60 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1adb58, Size(sizeof(textData1adb58)), nullptr, 0};

FrameData frameData1adb90 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1adbac = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1adb90, Size(sizeof(frameData1adb90)), nullptr, 0};

const void* items1adbdc_2[] = {&d1adb60, &d1adbac};

ControlList controlList1adbe4 = {2, items1adbdc_2};

ControlDescription d1adbec = {{0, 0x2878, 0, 0, 0, 300, 26, 0},
    &controlList1adbe4, Size(sizeof(controlList1adbe4)), nullptr, 0};

TextData textData1adc1c = {0x28a0, &font1a79b8};

ControlDescription d1adc24 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1adc1c, Size(sizeof(textData1adc1c)), nullptr, 0};

FrameData frameData1adc54 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1adc70 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1adc54, Size(sizeof(frameData1adc54)), nullptr, 0};

const void* items1adca0_2[] = {&d1adc24, &d1adc70};

ControlList controlList1adca8 = {2, items1adca0_2};

ControlDescription d1adcb0 = {{0, 0x28a0, 0, 0, 0, 300, 26, 0},
    &controlList1adca8, Size(sizeof(controlList1adca8)), nullptr, 0};

TextData textData1adce0 = {0x2832, &font1a79b8};

ControlDescription d1adce8 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1adce0, Size(sizeof(textData1adce0)), nullptr, 0};

FrameData frameData1add18 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1add34 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1add18, Size(sizeof(frameData1add18)), nullptr, 0};

const void* items1add64_2[] = {&d1adce8, &d1add34};

ControlList controlList1add6c = {2, items1add64_2};

ControlDescription d1add74 = {{0, 0x2832, 0, 0, 0, 300, 26, 0},
    &controlList1add6c, Size(sizeof(controlList1add6c)), nullptr, 0};

TextData textData1adda4 = {0x28aa, &font1a79b8};

ControlDescription d1addac = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1adda4, Size(sizeof(textData1adda4)), nullptr, 0};

FrameData frameData1adddc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1addf8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1adddc, Size(sizeof(frameData1adddc)), nullptr, 0};

const void* items1ade28_2[] = {&d1addac, &d1addf8};

ControlList controlList1ade30 = {2, items1ade28_2};

ControlDescription d1ade38 = {{0, 0x28aa, 0, 0, 0, 300, 26, 0},
    &controlList1ade30, Size(sizeof(controlList1ade30)), nullptr, 0};

TextData textData1ade68 = {0x2882, &font1a79b8};

ControlDescription d1ade70 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ade68, Size(sizeof(textData1ade68)), nullptr, 0};

FrameData frameData1adea0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1adebc = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1adea0, Size(sizeof(frameData1adea0)), nullptr, 0};

const void* items1adeec_2[] = {&d1ade70, &d1adebc};

ControlList controlList1adef4 = {2, items1adeec_2};

ControlDescription d1adefc = {{0, 0x2882, 0, 0, 0, 300, 26, 0},
    &controlList1adef4, Size(sizeof(controlList1adef4)), nullptr, 0};

TextData textData1adf2c = {0x28b4, &font1a79b8};

ControlDescription d1adf34 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1adf2c, Size(sizeof(textData1adf2c)), nullptr, 0};

FrameData frameData1adf64 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1adf80 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1adf64, Size(sizeof(frameData1adf64)), nullptr, 0};

const void* items1adfb0_2[] = {&d1adf34, &d1adf80};

ControlList controlList1adfb8 = {2, items1adfb0_2};

ControlDescription d1adfc0 = {{0, 0x28b4, 0, 0, 0, 300, 26, 0},
    &controlList1adfb8, Size(sizeof(controlList1adfb8)), nullptr, 0};

TextData textData1adff0 = {0x283c, &font1a79b8};

ControlDescription d1adff8 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1adff0, Size(sizeof(textData1adff0)), nullptr, 0};

FrameData frameData1ae028 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae044 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ae028, Size(sizeof(frameData1ae028)), nullptr, 0};

const void* items1ae074_2[] = {&d1adff8, &d1ae044};

ControlList controlList1ae07c = {2, items1ae074_2};

ControlDescription d1ae084 = {{0, 0x283c, 0, 0, 0, 300, 26, 0},
    &controlList1ae07c, Size(sizeof(controlList1ae07c)), nullptr, 0};

TextData textData1ae0b4 = {0x2846, &font1a79b8};

ControlDescription d1ae0bc = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ae0b4, Size(sizeof(textData1ae0b4)), nullptr, 0};

FrameData frameData1ae0ec = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae108 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ae0ec, Size(sizeof(frameData1ae0ec)), nullptr, 0};

const void* items1ae138_2[] = {&d1ae0bc, &d1ae108};

ControlList controlList1ae140 = {2, items1ae138_2};

ControlDescription d1ae148 = {{0, 0x2846, 0, 0, 0, 300, 26, 0},
    &controlList1ae140, Size(sizeof(controlList1ae140)), nullptr, 0};

TextData textData1ae178 = {0x288c, &font1a79b8};

ControlDescription d1ae180 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ae178, Size(sizeof(textData1ae178)), nullptr, 0};

FrameData frameData1ae1b0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae1cc = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ae1b0, Size(sizeof(frameData1ae1b0)), nullptr, 0};

const void* items1ae1fc_2[] = {&d1ae180, &d1ae1cc};

ControlList controlList1ae204 = {2, items1ae1fc_2};

ControlDescription d1ae20c = {{0, 0x288c, 0, 0, 0, 300, 26, 0},
    &controlList1ae204, Size(sizeof(controlList1ae204)), nullptr, 0};

TextData textData1ae23c = {0x28be, &font1a79b8};

ControlDescription d1ae244 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ae23c, Size(sizeof(textData1ae23c)), nullptr, 0};

FrameData frameData1ae274 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae290 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ae274, Size(sizeof(frameData1ae274)), nullptr, 0};

const void* items1ae2c0_2[] = {&d1ae244, &d1ae290};

ControlList controlList1ae2c8 = {2, items1ae2c0_2};

ControlDescription d1ae2d0 = {{0, 0x28be, 0, 0, 0, 300, 26, 0},
    &controlList1ae2c8, Size(sizeof(controlList1ae2c8)), nullptr, 0};

TextData textData1ae300 = {0x2850, &font1a79b8};

ControlDescription d1ae308 = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ae300, Size(sizeof(textData1ae300)), nullptr, 0};

FrameData frameData1ae338 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae354 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ae338, Size(sizeof(frameData1ae338)), nullptr, 0};

const void* items1ae384_2[] = {&d1ae308, &d1ae354};

ControlList controlList1ae38c = {2, items1ae384_2};

ControlDescription d1ae394 = {{0, 0x2850, 0, 0, 0, 300, 26, 0},
    &controlList1ae38c, Size(sizeof(controlList1ae38c)), nullptr, 0};

TextData textData1ae3c4 = {0x285a, &font1a79b8};

ControlDescription d1ae3cc = {{1, 1, 0, 2, 3, 298, 24, 0},
    &textData1ae3c4, Size(sizeof(textData1ae3c4)), nullptr, 0};

FrameData frameData1ae3fc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae418 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1ae3fc, Size(sizeof(frameData1ae3fc)), nullptr, 0};

const void* items1ae448_2[] = {&d1ae3cc, &d1ae418};

ControlList controlList1ae450 = {2, items1ae448_2};

ControlDescription d1ae458 = {{0, 0x285a, 0, 0, 0, 300, 26, 0},
    &controlList1ae450, Size(sizeof(controlList1ae450)), nullptr, 0};

const void* items1ae4c0_24[] = {&d1ad2bc, &d1ad380, &d1ad444, &d1ad508, &d1ad5cc, &d1ad690, &d1ad754, &d1ad818, &d1ad8dc, &d1ad9a0, &d1ada64, &d1adb28, &d1adbec, &d1adcb0, &d1add74, &d1ade38, &d1adefc, &d1adfc0, &d1ae084, &d1ae148, &d1ae20c, &d1ae2d0, &d1ae394, &d1ae458};

FrameData frameData1a84a8 = {colour::kHighlightEnd, colour::kHighlightStart, 0x31, 0, 0, 0, 0};

ControlDescription d1a84c4 = {{6, 0x44e, 0, 0, 0, 0, 0, 0x100},
    &frameData1a84a8, Size(sizeof(frameData1a84a8)), nullptr, 0};

ListData listData1ae520 = {{24, items1ae4c0_24}, &d1a84c4};

ControlDescription d1ae52c = {{2, 0x3e9, 0, 10, 45, 435, 195, 0},
    &listData1ae520, Size(sizeof(listData1ae520)), nullptr, 0};

const void* items1ae55c_2[] = {&d1ae490, &d1ae52c};

ControlList controlList1ae564 = {2, items1ae55c_2};

}  // namespace

extern "C" ControlDescription g_shutdownMessage[1] = {
    {{0, 0, 0x6c, 75, 139, 429, 225, 0},
     &controlList1ae564, Size(sizeof(controlList1ae564)), nullptr, 0}};

namespace {

TextData textData1ae59c = {3, &font1a79b8};

ControlDescription d1ae5a4 = {{1, 1, 0, 4, 2, 426, 18, 0},
    &textData1ae59c, Size(sizeof(textData1ae59c)), nullptr, 0};

const void* items1ae5d4_1[] = {&d1ae5a4};

ControlList controlList1ae5d8 = {1, items1ae5d4_1};

}  // namespace

extern "C" ControlDescription g_partitionEntryDescription[1] = {
    {{0, 0, 0, 75, 139, 350, 30, 0},
     &controlList1ae5d8, Size(sizeof(controlList1ae5d8)), nullptr, 0}};

namespace {

ListData listData1ae648 = {{0, nullptr}, &d1a84c4};

ControlDescription d1ae654 = {{2, 0x3e9, 0, 3, 65, 440, 200, 0},
    &listData1ae648, Size(sizeof(listData1ae648)), nullptr, 0};

TextData textData1ae610 = {0x1782, &font1a79b8};

ControlDescription d1ae618 = {{1, 0x3e8, 0, 10, 10, 400, 40, 0},
    &textData1ae610, Size(sizeof(textData1ae610)), nullptr, 0};

const void* items1ae684_2[] = {&d1ae654, &d1ae618};

ControlList controlList1ae68c = {2, items1ae684_2};

}  // namespace

extern "C" ControlDescription g_driveListDescription[1] = {
    {{0, 0, 0x74, 75, 139, 429, 225, 0},
     &controlList1ae68c, Size(sizeof(controlList1ae68c)), nullptr, 0}};

namespace {

TextData textData1ae6c4 = {3, &font1a79b8};

ControlDescription d1ae6cc = {{1, 1, 0, 4, 2, 426, 18, 0},
    &textData1ae6c4, Size(sizeof(textData1ae6c4)), nullptr, 0};

const void* items1ae6fc_1[] = {&d1ae6cc};

ControlList controlList1ae700 = {1, items1ae6fc_1};

}  // namespace

extern "C" ControlDescription g_savedTitleEntryDescription[1] = {
    {{0, 0, 0, 75, 139, 350, 30, 0},
     &controlList1ae700, Size(sizeof(controlList1ae700)), nullptr, 0}};

namespace {

ListData listData1ae770 = {{0, nullptr}, &d1a84c4};

ControlDescription d1ae77c = {{2, 0x3e9, 0, 3, 65, 440, 200, 0},
    &listData1ae770, Size(sizeof(listData1ae770)), nullptr, 0};

TextData textData1ae738 = {0x178a, &font1a79b8};

ControlDescription d1ae740 = {{1, 0x3e8, 0, 10, 10, 400, 40, 0},
    &textData1ae738, Size(sizeof(textData1ae738)), nullptr, 0};

const void* items1ae7ac_2[] = {&d1ae77c, &d1ae740};

ControlList controlList1ae7b4 = {2, items1ae7ac_2};

}  // namespace

extern "C" ControlDescription g_titleListDescription[1] = {
    {{0, 0, 0x76, 75, 139, 429, 225, 0},
     &controlList1ae7b4, Size(sizeof(controlList1ae7b4)), nullptr, 0}};

namespace {

FontDescription font1a7b20 = {0xe, 1, 0x4e25, colour::kText, 0, 1, 1, 6, 0};

TextData textData1ae7ec = {0, &font1a7b20};

ControlDescription d1ae7f4 = {{1, 0x64, 0, 10, 10, 430, 70, 0},
    &textData1ae7ec, Size(sizeof(textData1ae7ec)), nullptr, 0};

TextData textData1ae824 = {0, &font1a7b20};

ControlDescription d1ae82c = {{1, 0x65, 0, 10, 90, 430, 70, 0},
    &textData1ae824, Size(sizeof(textData1ae824)), nullptr, 0};

TextData textData1ae85c = {0, &font1a7b20};

ControlDescription d1ae864 = {{1, 0x66, 0, 10, 180, 430, 40, 0},
    &textData1ae85c, Size(sizeof(textData1ae85c)), nullptr, 0};

const void* items1ae894_3[] = {&d1ae7f4, &d1ae82c, &d1ae864};

ControlList controlList1ae8a0 = {3, items1ae894_3};

}  // namespace

extern "C" ControlDescription g_progressDescription[1] = {
    {{0, 0, 0x6d, 75, 139, 429, 225, 0},
     &controlList1ae8a0, Size(sizeof(controlList1ae8a0)), nullptr, 0}};

namespace {

FontDescription font1a7b44 = {0xc, 1, 0x4e2b, colour::kText, 0, 1, 1, 6, 0};

TextData textData1ae8d8 = {3, &font1a7b44};

ControlDescription d1ae8e0 = {{1, 0x6c, 0, 0, 4, 48, 44, 0},
    &textData1ae8d8, Size(sizeof(textData1ae8d8)), nullptr, 0};

FrameData frameData1ae910 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae92c = {{6, 3, 0, 0, 0, 48, 48, 0},
    &frameData1ae910, Size(sizeof(frameData1ae910)), nullptr, 0};

const void* items1ae95c_2[] = {&d1ae8e0, &d1ae92c};

ControlList controlList1ae964 = {2, items1ae95c_2};

ControlDescription d1ae96c = {{0, 0x68, 0, 0, 0, 48, 48, 0},
    &controlList1ae964, Size(sizeof(controlList1ae964)), nullptr, 0};

TextData textData1ae9a4 = {3, &font1a7b44};

ControlDescription d1ae9ac = {{1, 0x6c, 0, 0, 4, 48, 44, 0},
    &textData1ae9a4, Size(sizeof(textData1ae9a4)), nullptr, 0};

FrameData frameData1ae9dc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1ae9f8 = {{6, 3, 0, 0, 0, 48, 48, 0},
    &frameData1ae9dc, Size(sizeof(frameData1ae9dc)), nullptr, 0};

const void* items1aea28_2[] = {&d1ae9ac, &d1ae9f8};

ControlList controlList1aea30 = {2, items1aea28_2};

ControlDescription d1aea38 = {{0, 0x69, 0, 60, 0, 48, 48, 0},
    &controlList1aea30, Size(sizeof(controlList1aea30)), nullptr, 0};

TextData textData1aea78 = {3, &font1a7b44};

ControlDescription d1aea80 = {{1, 0x6c, 0, 0, 4, 48, 44, 0},
    &textData1aea78, Size(sizeof(textData1aea78)), nullptr, 0};

FrameData frameData1aeab0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aeacc = {{6, 3, 0, 0, 0, 48, 48, 0},
    &frameData1aeab0, Size(sizeof(frameData1aeab0)), nullptr, 0};

const void* items1aeafc_2[] = {&d1aea80, &d1aeacc};

ControlList controlList1aeb04 = {2, items1aeafc_2};

ControlDescription d1aeb0c = {{0, 0x6a, 0, 120, 0, 48, 48, 0},
    &controlList1aeb04, Size(sizeof(controlList1aeb04)), nullptr, 0};

TextData textData1aeb4c = {3, &font1a7b44};

ControlDescription d1aeb54 = {{1, 0x6c, 0, 0, 4, 48, 44, 0},
    &textData1aeb4c, Size(sizeof(textData1aeb4c)), nullptr, 0};

FrameData frameData1aeb84 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aeba0 = {{6, 3, 0, 0, 0, 48, 48, 0},
    &frameData1aeb84, Size(sizeof(frameData1aeb84)), nullptr, 0};

const void* items1aebd0_2[] = {&d1aeb54, &d1aeba0};

ControlList controlList1aebd8 = {2, items1aebd0_2};

ControlDescription d1aebe0 = {{0, 0x6b, 0, 180, 0, 48, 48, 0},
    &controlList1aebd8, Size(sizeof(controlList1aebd8)), nullptr, 0};

const void* items1aec30_4[] = {&d1ae96c, &d1aea38, &d1aeb0c, &d1aebe0};

const GridCell cells1c4de8_1[] = {{0, 0}};

const GridChildCells covers1ae99c = {1, cells1c4de8_1};

const GridCell cells1aea68_1[] = {{1, 0}};

const GridChildCells covers1aea70 = {1, cells1aea68_1};

const GridCell cells1aeb3c_1[] = {{2, 0}};

const GridChildCells covers1aeb44 = {1, cells1aeb3c_1};

const GridCell cells1aec10_1[] = {{3, 0}};

const GridChildCells covers1aec18 = {1, cells1aec10_1};

const GridChildCells* const childCells1aec20_4[] = {&covers1ae99c, &covers1aea70, &covers1aeb44, &covers1aec18};

GridData gridData1aec40 = {{4, items1aec30_4}, 4, 1, childCells1aec20_4, &d1a8510, 0};

ControlDescription d1aec5c = {{7, 0x64, 0, 100, 70, 300, 50, 0},
    &gridData1aec40, Size(sizeof(gridData1aec40)), nullptr, 0};

TextData textData1aec8c = {0x50, &font1a79b8};

ControlDescription d1aec94 = {{1, 0x66, 0, 20, 20, 200, 100, 0},
    &textData1aec8c, Size(sizeof(textData1aec8c)), nullptr, 0};

TextData textData1aecc4 = {0x51, &font1a79b8};

ControlDescription d1aeccc = {{1, 0, 0, 20, 150, 400, 60, 0},
    &textData1aecc4, Size(sizeof(textData1aecc4)), nullptr, 0};

const void* items1aecfc_3[] = {&d1aec5c, &d1aec94, &d1aeccc};

ControlList controlList1aed08 = {3, items1aecfc_3};

}  // namespace

extern "C" ControlDescription g_passcodeControlDescription[1] = {
    {{0, 0, 0x6e, 75, 139, 429, 225, 0},
     &controlList1aed08, Size(sizeof(controlList1aed08)), nullptr, 0}};

namespace {

FontDescription font1a7ad8 = {0xb, 1, 0x4e2a, colour::kText, 0, 1, 1, 2, 0};

TextData textData1aee04 = {0xc1e, &font1a7ad8};

ControlDescription d1aee0c = {{1, 1, 0, 0, 4, 42, 32, 0},
    &textData1aee04, Size(sizeof(textData1aee04)), nullptr, 0};

FrameData frameData1aee3c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aee58 = {{6, 2, 0, 0, 0, 42, 36, 0},
    &frameData1aee3c, Size(sizeof(frameData1aee3c)), nullptr, 0};

const void* items1aee88_2[] = {&d1aee0c, &d1aee58};

ControlList controlList1aee90 = {2, items1aee88_2};

ControlDescription d1aee98 = {{0, 0xc6f, 0, 58, 0, 42, 36, 0},
    &controlList1aee90, Size(sizeof(controlList1aee90)), nullptr, 0};

TextData textData1aed40 = {0xc1f, &font1a7ad8};

ControlDescription d1aed48 = {{1, 1, 0, 0, 4, 42, 32, 0},
    &textData1aed40, Size(sizeof(textData1aed40)), nullptr, 0};

FrameData frameData1aed78 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aed94 = {{6, 2, 0, 0, 0, 42, 36, 0},
    &frameData1aed78, Size(sizeof(frameData1aed78)), nullptr, 0};

const void* items1aedc4_2[] = {&d1aed48, &d1aed94};

ControlList controlList1aedcc = {2, items1aedc4_2};

ControlDescription d1aedd4 = {{0, 0xc70, 0, 0, 0, 42, 36, 0},
    &controlList1aedcc, Size(sizeof(controlList1aedcc)), nullptr, 0};

TextData textData1aeec8 = {0xc20, &font1a7ad8};

ControlDescription d1aeed0 = {{1, 1, 0, 0, 4, 70, 32, 0},
    &textData1aeec8, Size(sizeof(textData1aeec8)), nullptr, 0};

FrameData frameData1aef00 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aef1c = {{6, 2, 0, 0, 0, 70, 36, 0},
    &frameData1aef00, Size(sizeof(frameData1aef00)), nullptr, 0};

const void* items1aef4c_2[] = {&d1aeed0, &d1aef1c};

ControlList controlList1aef54 = {2, items1aef4c_2};

ControlDescription d1aef5c = {{0, 0xc71, 0, 116, 0, 70, 36, 0},
    &controlList1aef54, Size(sizeof(controlList1aef54)), nullptr, 0};

TextData textData1af1d8 = {0xc1c, &font1a7ad8};

ControlDescription d1af1e0 = {{1, 1, 0, 0, 4, 38, 32, 0},
    &textData1af1d8, Size(sizeof(textData1af1d8)), nullptr, 0};

FrameData frameData1af210 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af22c = {{6, 2, 0, 0, 0, 38, 36, 0},
    &frameData1af210, Size(sizeof(frameData1af210)), nullptr, 0};

const void* items1af25c_2[] = {&d1af1e0, &d1af22c};

ControlList controlList1af264 = {2, items1af25c_2};

ControlDescription d1af26c = {{0, 0xc6c, 0, 200, 0, 38, 36, 0},
    &controlList1af264, Size(sizeof(controlList1af264)), nullptr, 0};

TextData textData1af29c = {0xc1d, &font1a7ad8};

ControlDescription d1af2a4 = {{1, 1, 0, 0, 4, 42, 30, 0},
    &textData1af29c, Size(sizeof(textData1af29c)), nullptr, 0};

FrameData frameData1af2d4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af2f0 = {{6, 2, 0, 0, 0, 42, 34, 0},
    &frameData1af2d4, Size(sizeof(frameData1af2d4)), nullptr, 0};

const void* items1af320_2[] = {&d1af2a4, &d1af2f0};

ControlList controlList1af328 = {2, items1af320_2};

ControlDescription d1af330 = {{0, 0xc6d, 0, 250, 0, 42, 34, 0},
    &controlList1af328, Size(sizeof(controlList1af328)), nullptr, 0};

TextData textData1af360 = {0xc26, &font1a7ad8};

ControlDescription d1af368 = {{1, 1, 0, 0, 4, 50, 30, 0},
    &textData1af360, Size(sizeof(textData1af360)), nullptr, 0};

FrameData frameData1af398 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af3b4 = {{6, 2, 0, 0, 0, 50, 34, 0},
    &frameData1af398, Size(sizeof(frameData1af398)), nullptr, 0};

const void* items1af3e4_2[] = {&d1af368, &d1af3b4};

ControlList controlList1af3ec = {2, items1af3e4_2};

ControlDescription d1af3f4 = {{0, 0xc6e, 0, 300, 0, 50, 34, 0},
    &controlList1af3ec, Size(sizeof(controlList1af3ec)), nullptr, 0};

const void* items1af5d4_6[] = {&d1aee98, &d1aedd4, &d1aef5c, &d1af26c, &d1af330, &d1af3f4};

const GridCell cells1af544_1[] = {{0, 1}};

const GridChildCells covers1af54c = {1, cells1af544_1};

const GridCell cells1c4df0_1[] = {{0, 0}};

const GridChildCells covers1af53c = {1, cells1c4df0_1};

const GridCell cells1af554_1[] = {{0, 2}};

const GridChildCells covers1af55c = {1, cells1af554_1};

const GridCell cells1af58c_1[] = {{0, 3}};

const GridChildCells covers1af594 = {1, cells1af58c_1};

const GridCell cells1af59c_1[] = {{0, 4}};

const GridChildCells covers1af5a4 = {1, cells1af59c_1};

const GridCell cells1af5ac_1[] = {{0, 5}};

const GridChildCells covers1af5b4 = {1, cells1af5ac_1};

const GridChildCells* const childCells1af5bc_6[] = {&covers1af54c, &covers1af53c, &covers1af55c, &covers1af594, &covers1af5a4, &covers1af5b4};

GridData gridData1af5ec = {{6, items1af5d4_6}, 6, 1, childCells1af5bc_6, &d1a84c4, 1};

ControlDescription d1af608 = {{7, 0x64, 0, 26, 100, 440, 152, 0},
    &gridData1af5ec, Size(sizeof(gridData1af5ec)), nullptr, 0};

TextData textData1af494 = {0x4c, &font1a7ad8};

ControlDescription d1af49c = {{1, 0, 0, 265, 100, 10, 38, 0},
    &textData1af494, Size(sizeof(textData1af494)), nullptr, 0};

TextData textData1af424 = {0xc82, &font1a7ad8};

ControlDescription d1af42c = {{1, 0, 0, 71, 100, 10, 38, 0},
    &textData1af424, Size(sizeof(textData1af424)), nullptr, 0};

TextData textData1af45c = {0xc82, &font1a7ad8};

ControlDescription d1af464 = {{1, 0, 0, 129, 100, 10, 38, 0},
    &textData1af45c, Size(sizeof(textData1af45c)), nullptr, 0};

FontDescription font1a7afc = {0xb, 1, 0x4e25, colour::kText, 0, 1, 1, 6, 0};

TextData textData1af6b4 = {0xc21, &font1a7afc};

ControlDescription d1af6bc = {{1, 0x65, 0, 10, 40, 400, 30, 0},
    &textData1af6b4, Size(sizeof(textData1af6b4)), nullptr, 0};

const void* items1af6ec_5[] = {&d1af608, &d1af49c, &d1af42c, &d1af464, &d1af6bc};

ControlList controlList1af700 = {5, items1af6ec_5};

}  // namespace

extern "C" ControlDescription g_dateControlDescription[1] = {
    {{0, 0, 0x6a, 75, 139, 429, 225, 0},
     &controlList1af700, Size(sizeof(controlList1af700)), nullptr, 0}};

namespace {

TextData textData1aef8c = {0xc20, &font1a7ad8};

ControlDescription d1aef94 = {{1, 1, 0, 0, 4, 70, 32, 0},
    &textData1aef8c, Size(sizeof(textData1aef8c)), nullptr, 0};

FrameData frameData1aefc4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1aefe0 = {{6, 2, 0, 0, 0, 70, 36, 0},
    &frameData1aefc4, Size(sizeof(frameData1aefc4)), nullptr, 0};

const void* items1af010_2[] = {&d1aef94, &d1aefe0};

ControlList controlList1af018 = {2, items1af010_2};

ControlDescription d1af020 = {{0, 0xc71, 0, 0, 0, 70, 36, 0},
    &controlList1af018, Size(sizeof(controlList1af018)), nullptr, 0};

TextData textData1af114 = {0xc1e, &font1a7ad8};

ControlDescription d1af11c = {{1, 1, 0, 0, 4, 42, 32, 0},
    &textData1af114, Size(sizeof(textData1af114)), nullptr, 0};

FrameData frameData1af14c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af168 = {{6, 2, 0, 0, 0, 42, 36, 0},
    &frameData1af14c, Size(sizeof(frameData1af14c)), nullptr, 0};

const void* items1af198_2[] = {&d1af11c, &d1af168};

ControlList controlList1af1a0 = {2, items1af198_2};

ControlDescription d1af1a8 = {{0, 0xc6f, 0, 144, 0, 42, 36, 0},
    &controlList1af1a0, Size(sizeof(controlList1af1a0)), nullptr, 0};

TextData textData1af050 = {0xc1f, &font1a7ad8};

ControlDescription d1af058 = {{1, 1, 0, 0, 4, 42, 32, 0},
    &textData1af050, Size(sizeof(textData1af050)), nullptr, 0};

FrameData frameData1af088 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af0a4 = {{6, 2, 0, 0, 0, 42, 36, 0},
    &frameData1af088, Size(sizeof(frameData1af088)), nullptr, 0};

const void* items1af0d4_2[] = {&d1af058, &d1af0a4};

ControlList controlList1af0dc = {2, items1af0d4_2};

ControlDescription d1af0e4 = {{0, 0xc70, 0, 86, 0, 42, 36, 0},
    &controlList1af0dc, Size(sizeof(controlList1af0dc)), nullptr, 0};

const void* items1af650_6[] = {&d1af020, &d1af1a8, &d1af0e4, &d1af26c, &d1af330, &d1af3f4};

const GridCell cells1c4df8_1[] = {{0, 0}};

const GridChildCells covers1af564 = {1, cells1c4df8_1};

const GridCell cells1af57c_1[] = {{0, 2}};

const GridChildCells covers1af584 = {1, cells1af57c_1};

const GridCell cells1af56c_1[] = {{0, 1}};

const GridChildCells covers1af574 = {1, cells1af56c_1};

const GridChildCells* const childCells1af638_6[] = {&covers1af564, &covers1af584, &covers1af574, &covers1af594, &covers1af5a4, &covers1af5b4};

GridData gridData1af668 = {{6, items1af650_6}, 6, 1, childCells1af638_6, &d1a84c4, 1};

ControlDescription d1af684 = {{7, 0x64, 0, 26, 100, 440, 152, 0},
    &gridData1af668, Size(sizeof(gridData1af668)), nullptr, 0};

TextData textData1af4cc = {0xc82, &font1a7ad8};

ControlDescription d1af4d4 = {{1, 0, 0, 99, 100, 10, 38, 0},
    &textData1af4cc, Size(sizeof(textData1af4cc)), nullptr, 0};

TextData textData1af504 = {0xc82, &font1a7ad8};

ControlDescription d1af50c = {{1, 0, 0, 157, 100, 10, 38, 0},
    &textData1af504, Size(sizeof(textData1af504)), nullptr, 0};

const void* items1af738_5[] = {&d1af684, &d1af49c, &d1af4d4, &d1af50c, &d1af6bc};

ControlList controlList1af74c = {5, items1af738_5};

}  // namespace

extern "C" ControlDescription g_yearFirstControlDescription[1] = {
    {{0, 0, 0x6a, 75, 139, 429, 225, 0},
     &controlList1af74c, Size(sizeof(controlList1af74c)), nullptr, 0}};

namespace {

FontDescription font1a7928 = {0xe, 1, 0x4e23, colour::kText, 0, 1, 1, 0, 0};

TextData textData1af784 = {3, &font1a7928};

}  // namespace

extern "C" ControlDescription g_entryDescription[1] = {
    {{1, 0, 0, 0, 0, 420, 26, 0},
     &textData1af784, Size(sizeof(textData1af784)), nullptr, 0}};

namespace {

FontDescription font1a79dc = {0xe, 1, 0x4e25, colour::kText, 0, 1, 1, 2, 0};

TextData textData1b3128 = {0x2328, &font1a79dc};

ControlDescription d1b3130 = {{1, 0, 0, 7, 10, 184, 30, 0},
    &textData1b3128, Size(sizeof(textData1b3128)), nullptr, 0};

TextData textData1b3160 = {0x2328, &font1a79b8};

ControlDescription d1b3168 = {{1, 2, 0, 202, 10, 250, 30, 0},
    &textData1b3160, Size(sizeof(textData1b3160)), nullptr, 0};

TextData textData1af7bc = {0x2710, &font1a7928};

ControlDescription d1af7c4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1af7bc, Size(sizeof(textData1af7bc)), nullptr, 0};

FrameData frameData1af7f4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af810 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1af7f4, Size(sizeof(frameData1af7f4)), nullptr, 0};

const void* items1af840_2[] = {&d1af7c4, &d1af810};

ControlList controlList1af848 = {2, items1af840_2};

ControlDescription d1af850 = {{0, 0x2710, 0, 0, 0, 300, 26, 0},
    &controlList1af848, Size(sizeof(controlList1af848)), nullptr, 0};

TextData textData1af880 = {0x2711, &font1a7928};

ControlDescription d1af888 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1af880, Size(sizeof(textData1af880)), nullptr, 0};

FrameData frameData1af8b8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af8d4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1af8b8, Size(sizeof(frameData1af8b8)), nullptr, 0};

const void* items1af904_2[] = {&d1af888, &d1af8d4};

ControlList controlList1af90c = {2, items1af904_2};

ControlDescription d1af914 = {{0, 0x2711, 0, 0, 0, 300, 26, 0},
    &controlList1af90c, Size(sizeof(controlList1af90c)), nullptr, 0};

TextData textData1af944 = {0x2712, &font1a7928};

ControlDescription d1af94c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1af944, Size(sizeof(textData1af944)), nullptr, 0};

FrameData frameData1af97c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1af998 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1af97c, Size(sizeof(frameData1af97c)), nullptr, 0};

const void* items1af9c8_2[] = {&d1af94c, &d1af998};

ControlList controlList1af9d0 = {2, items1af9c8_2};

ControlDescription d1af9d8 = {{0, 0x2712, 0, 0, 0, 300, 26, 0},
    &controlList1af9d0, Size(sizeof(controlList1af9d0)), nullptr, 0};

TextData textData1afa08 = {0x2713, &font1a7928};

ControlDescription d1afa10 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afa08, Size(sizeof(textData1afa08)), nullptr, 0};

FrameData frameData1afa40 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afa5c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afa40, Size(sizeof(frameData1afa40)), nullptr, 0};

const void* items1afa8c_2[] = {&d1afa10, &d1afa5c};

ControlList controlList1afa94 = {2, items1afa8c_2};

ControlDescription d1afa9c = {{0, 0x2713, 0, 0, 0, 300, 26, 0},
    &controlList1afa94, Size(sizeof(controlList1afa94)), nullptr, 0};

TextData textData1afacc = {0x2714, &font1a7928};

ControlDescription d1afad4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afacc, Size(sizeof(textData1afacc)), nullptr, 0};

FrameData frameData1afb04 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afb20 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afb04, Size(sizeof(frameData1afb04)), nullptr, 0};

const void* items1afb50_2[] = {&d1afad4, &d1afb20};

ControlList controlList1afb58 = {2, items1afb50_2};

ControlDescription d1afb60 = {{0, 0x2714, 0, 0, 0, 300, 26, 0},
    &controlList1afb58, Size(sizeof(controlList1afb58)), nullptr, 0};

TextData textData1afb90 = {0x2715, &font1a7928};

ControlDescription d1afb98 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afb90, Size(sizeof(textData1afb90)), nullptr, 0};

FrameData frameData1afbc8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afbe4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afbc8, Size(sizeof(frameData1afbc8)), nullptr, 0};

const void* items1afc14_2[] = {&d1afb98, &d1afbe4};

ControlList controlList1afc1c = {2, items1afc14_2};

ControlDescription d1afc24 = {{0, 0x2715, 0, 0, 0, 300, 26, 0},
    &controlList1afc1c, Size(sizeof(controlList1afc1c)), nullptr, 0};

TextData textData1afc54 = {0x2716, &font1a7928};

ControlDescription d1afc5c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afc54, Size(sizeof(textData1afc54)), nullptr, 0};

FrameData frameData1afc8c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afca8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afc8c, Size(sizeof(frameData1afc8c)), nullptr, 0};

const void* items1afcd8_2[] = {&d1afc5c, &d1afca8};

ControlList controlList1afce0 = {2, items1afcd8_2};

ControlDescription d1afce8 = {{0, 0x2716, 0, 0, 0, 300, 26, 0},
    &controlList1afce0, Size(sizeof(controlList1afce0)), nullptr, 0};

TextData textData1afd18 = {0x2717, &font1a7928};

ControlDescription d1afd20 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afd18, Size(sizeof(textData1afd18)), nullptr, 0};

FrameData frameData1afd50 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afd6c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afd50, Size(sizeof(frameData1afd50)), nullptr, 0};

const void* items1afd9c_2[] = {&d1afd20, &d1afd6c};

ControlList controlList1afda4 = {2, items1afd9c_2};

ControlDescription d1afdac = {{0, 0x2717, 0, 0, 0, 300, 26, 0},
    &controlList1afda4, Size(sizeof(controlList1afda4)), nullptr, 0};

TextData textData1afddc = {0x2718, &font1a7928};

ControlDescription d1afde4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afddc, Size(sizeof(textData1afddc)), nullptr, 0};

FrameData frameData1afe14 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afe30 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afe14, Size(sizeof(frameData1afe14)), nullptr, 0};

const void* items1afe60_2[] = {&d1afde4, &d1afe30};

ControlList controlList1afe68 = {2, items1afe60_2};

ControlDescription d1afe70 = {{0, 0x2718, 0, 0, 0, 300, 26, 0},
    &controlList1afe68, Size(sizeof(controlList1afe68)), nullptr, 0};

TextData textData1afea0 = {0x2719, &font1a7928};

ControlDescription d1afea8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1afea0, Size(sizeof(textData1afea0)), nullptr, 0};

FrameData frameData1afed8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1afef4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1afed8, Size(sizeof(frameData1afed8)), nullptr, 0};

const void* items1aff24_2[] = {&d1afea8, &d1afef4};

ControlList controlList1aff2c = {2, items1aff24_2};

ControlDescription d1aff34 = {{0, 0x2719, 0, 0, 0, 300, 26, 0},
    &controlList1aff2c, Size(sizeof(controlList1aff2c)), nullptr, 0};

TextData textData1aff64 = {0x271a, &font1a7928};

ControlDescription d1aff6c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1aff64, Size(sizeof(textData1aff64)), nullptr, 0};

FrameData frameData1aff9c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1affb8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1aff9c, Size(sizeof(frameData1aff9c)), nullptr, 0};

const void* items1affe8_2[] = {&d1aff6c, &d1affb8};

ControlList controlList1afff0 = {2, items1affe8_2};

ControlDescription d1afff8 = {{0, 0x271a, 0, 0, 0, 300, 26, 0},
    &controlList1afff0, Size(sizeof(controlList1afff0)), nullptr, 0};

TextData textData1b0028 = {0x271b, &font1a7928};

ControlDescription d1b0030 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0028, Size(sizeof(textData1b0028)), nullptr, 0};

FrameData frameData1b0060 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b007c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0060, Size(sizeof(frameData1b0060)), nullptr, 0};

const void* items1b00ac_2[] = {&d1b0030, &d1b007c};

ControlList controlList1b00b4 = {2, items1b00ac_2};

ControlDescription d1b00bc = {{0, 0x271b, 0, 0, 0, 300, 26, 0},
    &controlList1b00b4, Size(sizeof(controlList1b00b4)), nullptr, 0};

TextData textData1b00ec = {0x271c, &font1a7928};

ControlDescription d1b00f4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b00ec, Size(sizeof(textData1b00ec)), nullptr, 0};

FrameData frameData1b0124 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0140 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0124, Size(sizeof(frameData1b0124)), nullptr, 0};

const void* items1b0170_2[] = {&d1b00f4, &d1b0140};

ControlList controlList1b0178 = {2, items1b0170_2};

ControlDescription d1b0180 = {{0, 0x271c, 0, 0, 0, 300, 26, 0},
    &controlList1b0178, Size(sizeof(controlList1b0178)), nullptr, 0};

TextData textData1b01b0 = {0x271d, &font1a7928};

ControlDescription d1b01b8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b01b0, Size(sizeof(textData1b01b0)), nullptr, 0};

FrameData frameData1b01e8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0204 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b01e8, Size(sizeof(frameData1b01e8)), nullptr, 0};

const void* items1b0234_2[] = {&d1b01b8, &d1b0204};

ControlList controlList1b023c = {2, items1b0234_2};

ControlDescription d1b0244 = {{0, 0x271d, 0, 0, 0, 300, 26, 0},
    &controlList1b023c, Size(sizeof(controlList1b023c)), nullptr, 0};

TextData textData1b0274 = {0x271e, &font1a7928};

ControlDescription d1b027c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0274, Size(sizeof(textData1b0274)), nullptr, 0};

FrameData frameData1b02ac = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b02c8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b02ac, Size(sizeof(frameData1b02ac)), nullptr, 0};

const void* items1b02f8_2[] = {&d1b027c, &d1b02c8};

ControlList controlList1b0300 = {2, items1b02f8_2};

ControlDescription d1b0308 = {{0, 0x271e, 0, 0, 0, 300, 26, 0},
    &controlList1b0300, Size(sizeof(controlList1b0300)), nullptr, 0};

TextData textData1b0338 = {0x271f, &font1a7928};

ControlDescription d1b0340 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0338, Size(sizeof(textData1b0338)), nullptr, 0};

FrameData frameData1b0370 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b038c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0370, Size(sizeof(frameData1b0370)), nullptr, 0};

const void* items1b03bc_2[] = {&d1b0340, &d1b038c};

ControlList controlList1b03c4 = {2, items1b03bc_2};

ControlDescription d1b03cc = {{0, 0x271f, 0, 0, 0, 300, 26, 0},
    &controlList1b03c4, Size(sizeof(controlList1b03c4)), nullptr, 0};

TextData textData1b03fc = {0x2720, &font1a7928};

ControlDescription d1b0404 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b03fc, Size(sizeof(textData1b03fc)), nullptr, 0};

FrameData frameData1b0434 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0450 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0434, Size(sizeof(frameData1b0434)), nullptr, 0};

const void* items1b0480_2[] = {&d1b0404, &d1b0450};

ControlList controlList1b0488 = {2, items1b0480_2};

ControlDescription d1b0490 = {{0, 0x2720, 0, 0, 0, 300, 26, 0},
    &controlList1b0488, Size(sizeof(controlList1b0488)), nullptr, 0};

TextData textData1b04c0 = {0x2721, &font1a7928};

ControlDescription d1b04c8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b04c0, Size(sizeof(textData1b04c0)), nullptr, 0};

FrameData frameData1b04f8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0514 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b04f8, Size(sizeof(frameData1b04f8)), nullptr, 0};

const void* items1b0544_2[] = {&d1b04c8, &d1b0514};

ControlList controlList1b054c = {2, items1b0544_2};

ControlDescription d1b0554 = {{0, 0x2721, 0, 0, 0, 300, 26, 0},
    &controlList1b054c, Size(sizeof(controlList1b054c)), nullptr, 0};

TextData textData1b0584 = {0x2722, &font1a7928};

ControlDescription d1b058c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0584, Size(sizeof(textData1b0584)), nullptr, 0};

FrameData frameData1b05bc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b05d8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b05bc, Size(sizeof(frameData1b05bc)), nullptr, 0};

const void* items1b0608_2[] = {&d1b058c, &d1b05d8};

ControlList controlList1b0610 = {2, items1b0608_2};

ControlDescription d1b0618 = {{0, 0x2722, 0, 0, 0, 300, 26, 0},
    &controlList1b0610, Size(sizeof(controlList1b0610)), nullptr, 0};

TextData textData1b0648 = {0x2723, &font1a7928};

ControlDescription d1b0650 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0648, Size(sizeof(textData1b0648)), nullptr, 0};

FrameData frameData1b0680 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b069c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0680, Size(sizeof(frameData1b0680)), nullptr, 0};

const void* items1b06cc_2[] = {&d1b0650, &d1b069c};

ControlList controlList1b06d4 = {2, items1b06cc_2};

ControlDescription d1b06dc = {{0, 0x2723, 0, 0, 0, 300, 26, 0},
    &controlList1b06d4, Size(sizeof(controlList1b06d4)), nullptr, 0};

TextData textData1b070c = {0x2724, &font1a7928};

ControlDescription d1b0714 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b070c, Size(sizeof(textData1b070c)), nullptr, 0};

FrameData frameData1b0744 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0760 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0744, Size(sizeof(frameData1b0744)), nullptr, 0};

const void* items1b0790_2[] = {&d1b0714, &d1b0760};

ControlList controlList1b0798 = {2, items1b0790_2};

ControlDescription d1b07a0 = {{0, 0x2724, 0, 0, 0, 300, 26, 0},
    &controlList1b0798, Size(sizeof(controlList1b0798)), nullptr, 0};

TextData textData1b07d0 = {0x2725, &font1a7928};

ControlDescription d1b07d8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b07d0, Size(sizeof(textData1b07d0)), nullptr, 0};

FrameData frameData1b0808 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0824 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0808, Size(sizeof(frameData1b0808)), nullptr, 0};

const void* items1b0854_2[] = {&d1b07d8, &d1b0824};

ControlList controlList1b085c = {2, items1b0854_2};

ControlDescription d1b0864 = {{0, 0x2725, 0, 0, 0, 300, 26, 0},
    &controlList1b085c, Size(sizeof(controlList1b085c)), nullptr, 0};

TextData textData1b0894 = {0x2726, &font1a7928};

ControlDescription d1b089c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0894, Size(sizeof(textData1b0894)), nullptr, 0};

FrameData frameData1b08cc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b08e8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b08cc, Size(sizeof(frameData1b08cc)), nullptr, 0};

const void* items1b0918_2[] = {&d1b089c, &d1b08e8};

ControlList controlList1b0920 = {2, items1b0918_2};

ControlDescription d1b0928 = {{0, 0x2726, 0, 0, 0, 300, 26, 0},
    &controlList1b0920, Size(sizeof(controlList1b0920)), nullptr, 0};

TextData textData1b0958 = {0x2727, &font1a7928};

ControlDescription d1b0960 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0958, Size(sizeof(textData1b0958)), nullptr, 0};

FrameData frameData1b0990 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b09ac = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0990, Size(sizeof(frameData1b0990)), nullptr, 0};

const void* items1b09dc_2[] = {&d1b0960, &d1b09ac};

ControlList controlList1b09e4 = {2, items1b09dc_2};

ControlDescription d1b09ec = {{0, 0x2727, 0, 0, 0, 300, 26, 0},
    &controlList1b09e4, Size(sizeof(controlList1b09e4)), nullptr, 0};

TextData textData1b0a1c = {0x2728, &font1a7928};

ControlDescription d1b0a24 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0a1c, Size(sizeof(textData1b0a1c)), nullptr, 0};

FrameData frameData1b0a54 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0a70 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0a54, Size(sizeof(frameData1b0a54)), nullptr, 0};

const void* items1b0aa0_2[] = {&d1b0a24, &d1b0a70};

ControlList controlList1b0aa8 = {2, items1b0aa0_2};

ControlDescription d1b0ab0 = {{0, 0x2728, 0, 0, 0, 300, 26, 0},
    &controlList1b0aa8, Size(sizeof(controlList1b0aa8)), nullptr, 0};

TextData textData1b0ae0 = {0x2729, &font1a7928};

ControlDescription d1b0ae8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0ae0, Size(sizeof(textData1b0ae0)), nullptr, 0};

FrameData frameData1b0b18 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0b34 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0b18, Size(sizeof(frameData1b0b18)), nullptr, 0};

const void* items1b0b64_2[] = {&d1b0ae8, &d1b0b34};

ControlList controlList1b0b6c = {2, items1b0b64_2};

ControlDescription d1b0b74 = {{0, 0x2729, 0, 0, 0, 300, 26, 0},
    &controlList1b0b6c, Size(sizeof(controlList1b0b6c)), nullptr, 0};

TextData textData1b0ba4 = {0x272a, &font1a7928};

ControlDescription d1b0bac = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0ba4, Size(sizeof(textData1b0ba4)), nullptr, 0};

FrameData frameData1b0bdc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0bf8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0bdc, Size(sizeof(frameData1b0bdc)), nullptr, 0};

const void* items1b0c28_2[] = {&d1b0bac, &d1b0bf8};

ControlList controlList1b0c30 = {2, items1b0c28_2};

ControlDescription d1b0c38 = {{0, 0x272a, 0, 0, 0, 300, 26, 0},
    &controlList1b0c30, Size(sizeof(controlList1b0c30)), nullptr, 0};

TextData textData1b0c68 = {0x272b, &font1a7928};

ControlDescription d1b0c70 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0c68, Size(sizeof(textData1b0c68)), nullptr, 0};

FrameData frameData1b0ca0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0cbc = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0ca0, Size(sizeof(frameData1b0ca0)), nullptr, 0};

const void* items1b0cec_2[] = {&d1b0c70, &d1b0cbc};

ControlList controlList1b0cf4 = {2, items1b0cec_2};

ControlDescription d1b0cfc = {{0, 0x272b, 0, 0, 0, 300, 26, 0},
    &controlList1b0cf4, Size(sizeof(controlList1b0cf4)), nullptr, 0};

TextData textData1b0d2c = {0x272c, &font1a7928};

ControlDescription d1b0d34 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0d2c, Size(sizeof(textData1b0d2c)), nullptr, 0};

FrameData frameData1b0d64 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0d80 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0d64, Size(sizeof(frameData1b0d64)), nullptr, 0};

const void* items1b0db0_2[] = {&d1b0d34, &d1b0d80};

ControlList controlList1b0db8 = {2, items1b0db0_2};

ControlDescription d1b0dc0 = {{0, 0x272c, 0, 0, 0, 300, 26, 0},
    &controlList1b0db8, Size(sizeof(controlList1b0db8)), nullptr, 0};

TextData textData1b0df0 = {0x272d, &font1a7928};

ControlDescription d1b0df8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0df0, Size(sizeof(textData1b0df0)), nullptr, 0};

FrameData frameData1b0e28 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0e44 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0e28, Size(sizeof(frameData1b0e28)), nullptr, 0};

const void* items1b0e74_2[] = {&d1b0df8, &d1b0e44};

ControlList controlList1b0e7c = {2, items1b0e74_2};

ControlDescription d1b0e84 = {{0, 0x272d, 0, 0, 0, 300, 26, 0},
    &controlList1b0e7c, Size(sizeof(controlList1b0e7c)), nullptr, 0};

TextData textData1b0eb4 = {0x272e, &font1a7928};

ControlDescription d1b0ebc = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0eb4, Size(sizeof(textData1b0eb4)), nullptr, 0};

FrameData frameData1b0eec = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0f08 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0eec, Size(sizeof(frameData1b0eec)), nullptr, 0};

const void* items1b0f38_2[] = {&d1b0ebc, &d1b0f08};

ControlList controlList1b0f40 = {2, items1b0f38_2};

ControlDescription d1b0f48 = {{0, 0x272e, 0, 0, 0, 300, 26, 0},
    &controlList1b0f40, Size(sizeof(controlList1b0f40)), nullptr, 0};

TextData textData1b0f78 = {0x272f, &font1a7928};

ControlDescription d1b0f80 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b0f78, Size(sizeof(textData1b0f78)), nullptr, 0};

FrameData frameData1b0fb0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b0fcc = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b0fb0, Size(sizeof(frameData1b0fb0)), nullptr, 0};

const void* items1b0ffc_2[] = {&d1b0f80, &d1b0fcc};

ControlList controlList1b1004 = {2, items1b0ffc_2};

ControlDescription d1b100c = {{0, 0x272f, 0, 0, 0, 300, 26, 0},
    &controlList1b1004, Size(sizeof(controlList1b1004)), nullptr, 0};

TextData textData1b103c = {0x2730, &font1a7928};

ControlDescription d1b1044 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b103c, Size(sizeof(textData1b103c)), nullptr, 0};

FrameData frameData1b1074 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1090 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1074, Size(sizeof(frameData1b1074)), nullptr, 0};

const void* items1b10c0_2[] = {&d1b1044, &d1b1090};

ControlList controlList1b10c8 = {2, items1b10c0_2};

ControlDescription d1b10d0 = {{0, 0x2730, 0, 0, 0, 300, 26, 0},
    &controlList1b10c8, Size(sizeof(controlList1b10c8)), nullptr, 0};

TextData textData1b1100 = {0x2731, &font1a7928};

ControlDescription d1b1108 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1100, Size(sizeof(textData1b1100)), nullptr, 0};

FrameData frameData1b1138 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1154 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1138, Size(sizeof(frameData1b1138)), nullptr, 0};

const void* items1b1184_2[] = {&d1b1108, &d1b1154};

ControlList controlList1b118c = {2, items1b1184_2};

ControlDescription d1b1194 = {{0, 0x2731, 0, 0, 0, 300, 26, 0},
    &controlList1b118c, Size(sizeof(controlList1b118c)), nullptr, 0};

TextData textData1b11c4 = {0x2732, &font1a7928};

ControlDescription d1b11cc = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b11c4, Size(sizeof(textData1b11c4)), nullptr, 0};

FrameData frameData1b11fc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1218 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b11fc, Size(sizeof(frameData1b11fc)), nullptr, 0};

const void* items1b1248_2[] = {&d1b11cc, &d1b1218};

ControlList controlList1b1250 = {2, items1b1248_2};

ControlDescription d1b1258 = {{0, 0x2732, 0, 0, 0, 300, 26, 0},
    &controlList1b1250, Size(sizeof(controlList1b1250)), nullptr, 0};

TextData textData1b1288 = {0x2733, &font1a7928};

ControlDescription d1b1290 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1288, Size(sizeof(textData1b1288)), nullptr, 0};

FrameData frameData1b12c0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b12dc = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b12c0, Size(sizeof(frameData1b12c0)), nullptr, 0};

const void* items1b130c_2[] = {&d1b1290, &d1b12dc};

ControlList controlList1b1314 = {2, items1b130c_2};

ControlDescription d1b131c = {{0, 0x2733, 0, 0, 0, 300, 26, 0},
    &controlList1b1314, Size(sizeof(controlList1b1314)), nullptr, 0};

TextData textData1b134c = {0x2734, &font1a7928};

ControlDescription d1b1354 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b134c, Size(sizeof(textData1b134c)), nullptr, 0};

FrameData frameData1b1384 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b13a0 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1384, Size(sizeof(frameData1b1384)), nullptr, 0};

const void* items1b13d0_2[] = {&d1b1354, &d1b13a0};

ControlList controlList1b13d8 = {2, items1b13d0_2};

ControlDescription d1b13e0 = {{0, 0x2734, 0, 0, 0, 300, 26, 0},
    &controlList1b13d8, Size(sizeof(controlList1b13d8)), nullptr, 0};

TextData textData1b1410 = {0x2735, &font1a7928};

ControlDescription d1b1418 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1410, Size(sizeof(textData1b1410)), nullptr, 0};

FrameData frameData1b1448 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1464 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1448, Size(sizeof(frameData1b1448)), nullptr, 0};

const void* items1b1494_2[] = {&d1b1418, &d1b1464};

ControlList controlList1b149c = {2, items1b1494_2};

ControlDescription d1b14a4 = {{0, 0x2735, 0, 0, 0, 300, 26, 0},
    &controlList1b149c, Size(sizeof(controlList1b149c)), nullptr, 0};

TextData textData1b14d4 = {0x2736, &font1a7928};

ControlDescription d1b14dc = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b14d4, Size(sizeof(textData1b14d4)), nullptr, 0};

FrameData frameData1b150c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1528 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b150c, Size(sizeof(frameData1b150c)), nullptr, 0};

const void* items1b1558_2[] = {&d1b14dc, &d1b1528};

ControlList controlList1b1560 = {2, items1b1558_2};

ControlDescription d1b1568 = {{0, 0x2736, 0, 0, 0, 300, 26, 0},
    &controlList1b1560, Size(sizeof(controlList1b1560)), nullptr, 0};

TextData textData1b1598 = {0x2737, &font1a7928};

ControlDescription d1b15a0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1598, Size(sizeof(textData1b1598)), nullptr, 0};

FrameData frameData1b15d0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b15ec = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b15d0, Size(sizeof(frameData1b15d0)), nullptr, 0};

const void* items1b161c_2[] = {&d1b15a0, &d1b15ec};

ControlList controlList1b1624 = {2, items1b161c_2};

ControlDescription d1b162c = {{0, 0x2737, 0, 0, 0, 300, 26, 0},
    &controlList1b1624, Size(sizeof(controlList1b1624)), nullptr, 0};

TextData textData1b165c = {0x2738, &font1a7928};

ControlDescription d1b1664 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b165c, Size(sizeof(textData1b165c)), nullptr, 0};

FrameData frameData1b1694 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b16b0 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1694, Size(sizeof(frameData1b1694)), nullptr, 0};

const void* items1b16e0_2[] = {&d1b1664, &d1b16b0};

ControlList controlList1b16e8 = {2, items1b16e0_2};

ControlDescription d1b16f0 = {{0, 0x2738, 0, 0, 0, 300, 26, 0},
    &controlList1b16e8, Size(sizeof(controlList1b16e8)), nullptr, 0};

TextData textData1b1720 = {0x2739, &font1a7928};

ControlDescription d1b1728 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1720, Size(sizeof(textData1b1720)), nullptr, 0};

FrameData frameData1b1758 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1774 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1758, Size(sizeof(frameData1b1758)), nullptr, 0};

const void* items1b17a4_2[] = {&d1b1728, &d1b1774};

ControlList controlList1b17ac = {2, items1b17a4_2};

ControlDescription d1b17b4 = {{0, 0x2739, 0, 0, 0, 300, 26, 0},
    &controlList1b17ac, Size(sizeof(controlList1b17ac)), nullptr, 0};

TextData textData1b17e4 = {0x273a, &font1a7928};

ControlDescription d1b17ec = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b17e4, Size(sizeof(textData1b17e4)), nullptr, 0};

FrameData frameData1b181c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1838 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b181c, Size(sizeof(frameData1b181c)), nullptr, 0};

const void* items1b1868_2[] = {&d1b17ec, &d1b1838};

ControlList controlList1b1870 = {2, items1b1868_2};

ControlDescription d1b1878 = {{0, 0x273a, 0, 0, 0, 300, 26, 0},
    &controlList1b1870, Size(sizeof(controlList1b1870)), nullptr, 0};

TextData textData1b18a8 = {0x273b, &font1a7928};

ControlDescription d1b18b0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b18a8, Size(sizeof(textData1b18a8)), nullptr, 0};

FrameData frameData1b18e0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b18fc = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b18e0, Size(sizeof(frameData1b18e0)), nullptr, 0};

const void* items1b192c_2[] = {&d1b18b0, &d1b18fc};

ControlList controlList1b1934 = {2, items1b192c_2};

ControlDescription d1b193c = {{0, 0x273b, 0, 0, 0, 300, 26, 0},
    &controlList1b1934, Size(sizeof(controlList1b1934)), nullptr, 0};

TextData textData1b196c = {0x273c, &font1a7928};

ControlDescription d1b1974 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b196c, Size(sizeof(textData1b196c)), nullptr, 0};

FrameData frameData1b19a4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b19c0 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b19a4, Size(sizeof(frameData1b19a4)), nullptr, 0};

const void* items1b19f0_2[] = {&d1b1974, &d1b19c0};

ControlList controlList1b19f8 = {2, items1b19f0_2};

ControlDescription d1b1a00 = {{0, 0x273c, 0, 0, 0, 300, 26, 0},
    &controlList1b19f8, Size(sizeof(controlList1b19f8)), nullptr, 0};

TextData textData1b1a30 = {0x273d, &font1a7928};

ControlDescription d1b1a38 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1a30, Size(sizeof(textData1b1a30)), nullptr, 0};

FrameData frameData1b1a68 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1a84 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1a68, Size(sizeof(frameData1b1a68)), nullptr, 0};

const void* items1b1ab4_2[] = {&d1b1a38, &d1b1a84};

ControlList controlList1b1abc = {2, items1b1ab4_2};

ControlDescription d1b1ac4 = {{0, 0x273d, 0, 0, 0, 300, 26, 0},
    &controlList1b1abc, Size(sizeof(controlList1b1abc)), nullptr, 0};

TextData textData1b1af4 = {0x273e, &font1a7928};

ControlDescription d1b1afc = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1af4, Size(sizeof(textData1b1af4)), nullptr, 0};

FrameData frameData1b1b2c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1b48 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1b2c, Size(sizeof(frameData1b1b2c)), nullptr, 0};

const void* items1b1b78_2[] = {&d1b1afc, &d1b1b48};

ControlList controlList1b1b80 = {2, items1b1b78_2};

ControlDescription d1b1b88 = {{0, 0x273e, 0, 0, 0, 300, 26, 0},
    &controlList1b1b80, Size(sizeof(controlList1b1b80)), nullptr, 0};

TextData textData1b1bb8 = {0x273f, &font1a7928};

ControlDescription d1b1bc0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1bb8, Size(sizeof(textData1b1bb8)), nullptr, 0};

FrameData frameData1b1bf0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1c0c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1bf0, Size(sizeof(frameData1b1bf0)), nullptr, 0};

const void* items1b1c3c_2[] = {&d1b1bc0, &d1b1c0c};

ControlList controlList1b1c44 = {2, items1b1c3c_2};

ControlDescription d1b1c4c = {{0, 0x273f, 0, 0, 0, 300, 26, 0},
    &controlList1b1c44, Size(sizeof(controlList1b1c44)), nullptr, 0};

TextData textData1b1c7c = {0x2740, &font1a7928};

ControlDescription d1b1c84 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1c7c, Size(sizeof(textData1b1c7c)), nullptr, 0};

FrameData frameData1b1cb4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1cd0 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1cb4, Size(sizeof(frameData1b1cb4)), nullptr, 0};

const void* items1b1d00_2[] = {&d1b1c84, &d1b1cd0};

ControlList controlList1b1d08 = {2, items1b1d00_2};

ControlDescription d1b1d10 = {{0, 0x2740, 0, 0, 0, 300, 26, 0},
    &controlList1b1d08, Size(sizeof(controlList1b1d08)), nullptr, 0};

TextData textData1b1d40 = {0x2741, &font1a7928};

ControlDescription d1b1d48 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1d40, Size(sizeof(textData1b1d40)), nullptr, 0};

FrameData frameData1b1d78 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1d94 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1d78, Size(sizeof(frameData1b1d78)), nullptr, 0};

const void* items1b1dc4_2[] = {&d1b1d48, &d1b1d94};

ControlList controlList1b1dcc = {2, items1b1dc4_2};

ControlDescription d1b1dd4 = {{0, 0x2741, 0, 0, 0, 300, 26, 0},
    &controlList1b1dcc, Size(sizeof(controlList1b1dcc)), nullptr, 0};

TextData textData1b1e04 = {0x2742, &font1a7928};

ControlDescription d1b1e0c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1e04, Size(sizeof(textData1b1e04)), nullptr, 0};

FrameData frameData1b1e3c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1e58 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1e3c, Size(sizeof(frameData1b1e3c)), nullptr, 0};

const void* items1b1e88_2[] = {&d1b1e0c, &d1b1e58};

ControlList controlList1b1e90 = {2, items1b1e88_2};

ControlDescription d1b1e98 = {{0, 0x2742, 0, 0, 0, 300, 26, 0},
    &controlList1b1e90, Size(sizeof(controlList1b1e90)), nullptr, 0};

TextData textData1b1ec8 = {0x2743, &font1a7928};

ControlDescription d1b1ed0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1ec8, Size(sizeof(textData1b1ec8)), nullptr, 0};

FrameData frameData1b1f00 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1f1c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1f00, Size(sizeof(frameData1b1f00)), nullptr, 0};

const void* items1b1f4c_2[] = {&d1b1ed0, &d1b1f1c};

ControlList controlList1b1f54 = {2, items1b1f4c_2};

ControlDescription d1b1f5c = {{0, 0x2743, 0, 0, 0, 300, 26, 0},
    &controlList1b1f54, Size(sizeof(controlList1b1f54)), nullptr, 0};

TextData textData1b1f8c = {0x2744, &font1a7928};

ControlDescription d1b1f94 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b1f8c, Size(sizeof(textData1b1f8c)), nullptr, 0};

FrameData frameData1b1fc4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b1fe0 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b1fc4, Size(sizeof(frameData1b1fc4)), nullptr, 0};

const void* items1b2010_2[] = {&d1b1f94, &d1b1fe0};

ControlList controlList1b2018 = {2, items1b2010_2};

ControlDescription d1b2020 = {{0, 0x2744, 0, 0, 0, 300, 26, 0},
    &controlList1b2018, Size(sizeof(controlList1b2018)), nullptr, 0};

TextData textData1b2050 = {0x2745, &font1a7928};

ControlDescription d1b2058 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2050, Size(sizeof(textData1b2050)), nullptr, 0};

FrameData frameData1b2088 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b20a4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2088, Size(sizeof(frameData1b2088)), nullptr, 0};

const void* items1b20d4_2[] = {&d1b2058, &d1b20a4};

ControlList controlList1b20dc = {2, items1b20d4_2};

ControlDescription d1b20e4 = {{0, 0x2745, 0, 0, 0, 300, 26, 0},
    &controlList1b20dc, Size(sizeof(controlList1b20dc)), nullptr, 0};

TextData textData1b2114 = {0x2746, &font1a7928};

ControlDescription d1b211c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2114, Size(sizeof(textData1b2114)), nullptr, 0};

FrameData frameData1b214c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2168 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b214c, Size(sizeof(frameData1b214c)), nullptr, 0};

const void* items1b2198_2[] = {&d1b211c, &d1b2168};

ControlList controlList1b21a0 = {2, items1b2198_2};

ControlDescription d1b21a8 = {{0, 0x2746, 0, 0, 0, 300, 26, 0},
    &controlList1b21a0, Size(sizeof(controlList1b21a0)), nullptr, 0};

TextData textData1b21d8 = {0x2747, &font1a7928};

ControlDescription d1b21e0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b21d8, Size(sizeof(textData1b21d8)), nullptr, 0};

FrameData frameData1b2210 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b222c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2210, Size(sizeof(frameData1b2210)), nullptr, 0};

const void* items1b225c_2[] = {&d1b21e0, &d1b222c};

ControlList controlList1b2264 = {2, items1b225c_2};

ControlDescription d1b226c = {{0, 0x2747, 0, 0, 0, 300, 26, 0},
    &controlList1b2264, Size(sizeof(controlList1b2264)), nullptr, 0};

TextData textData1b229c = {0x2748, &font1a7928};

ControlDescription d1b22a4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b229c, Size(sizeof(textData1b229c)), nullptr, 0};

FrameData frameData1b22d4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b22f0 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b22d4, Size(sizeof(frameData1b22d4)), nullptr, 0};

const void* items1b2320_2[] = {&d1b22a4, &d1b22f0};

ControlList controlList1b2328 = {2, items1b2320_2};

ControlDescription d1b2330 = {{0, 0x2748, 0, 0, 0, 300, 26, 0},
    &controlList1b2328, Size(sizeof(controlList1b2328)), nullptr, 0};

TextData textData1b2360 = {0x2749, &font1a7928};

ControlDescription d1b2368 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2360, Size(sizeof(textData1b2360)), nullptr, 0};

FrameData frameData1b2398 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b23b4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2398, Size(sizeof(frameData1b2398)), nullptr, 0};

const void* items1b23e4_2[] = {&d1b2368, &d1b23b4};

ControlList controlList1b23ec = {2, items1b23e4_2};

ControlDescription d1b23f4 = {{0, 0x2749, 0, 0, 0, 300, 26, 0},
    &controlList1b23ec, Size(sizeof(controlList1b23ec)), nullptr, 0};

TextData textData1b2424 = {0x274a, &font1a7928};

ControlDescription d1b242c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2424, Size(sizeof(textData1b2424)), nullptr, 0};

FrameData frameData1b245c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2478 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b245c, Size(sizeof(frameData1b245c)), nullptr, 0};

const void* items1b24a8_2[] = {&d1b242c, &d1b2478};

ControlList controlList1b24b0 = {2, items1b24a8_2};

ControlDescription d1b24b8 = {{0, 0x274a, 0, 0, 0, 300, 26, 0},
    &controlList1b24b0, Size(sizeof(controlList1b24b0)), nullptr, 0};

TextData textData1b24e8 = {0x274b, &font1a7928};

ControlDescription d1b24f0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b24e8, Size(sizeof(textData1b24e8)), nullptr, 0};

FrameData frameData1b2520 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b253c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2520, Size(sizeof(frameData1b2520)), nullptr, 0};

const void* items1b256c_2[] = {&d1b24f0, &d1b253c};

ControlList controlList1b2574 = {2, items1b256c_2};

ControlDescription d1b257c = {{0, 0x274b, 0, 0, 0, 300, 26, 0},
    &controlList1b2574, Size(sizeof(controlList1b2574)), nullptr, 0};

TextData textData1b25ac = {0x274c, &font1a7928};

ControlDescription d1b25b4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b25ac, Size(sizeof(textData1b25ac)), nullptr, 0};

FrameData frameData1b25e4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2600 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b25e4, Size(sizeof(frameData1b25e4)), nullptr, 0};

const void* items1b2630_2[] = {&d1b25b4, &d1b2600};

ControlList controlList1b2638 = {2, items1b2630_2};

ControlDescription d1b2640 = {{0, 0x274c, 0, 0, 0, 300, 26, 0},
    &controlList1b2638, Size(sizeof(controlList1b2638)), nullptr, 0};

TextData textData1b2670 = {0x274d, &font1a7928};

ControlDescription d1b2678 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2670, Size(sizeof(textData1b2670)), nullptr, 0};

FrameData frameData1b26a8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b26c4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b26a8, Size(sizeof(frameData1b26a8)), nullptr, 0};

const void* items1b26f4_2[] = {&d1b2678, &d1b26c4};

ControlList controlList1b26fc = {2, items1b26f4_2};

ControlDescription d1b2704 = {{0, 0x274d, 0, 0, 0, 300, 26, 0},
    &controlList1b26fc, Size(sizeof(controlList1b26fc)), nullptr, 0};

TextData textData1b2734 = {0x274e, &font1a7928};

ControlDescription d1b273c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2734, Size(sizeof(textData1b2734)), nullptr, 0};

FrameData frameData1b276c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2788 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b276c, Size(sizeof(frameData1b276c)), nullptr, 0};

const void* items1b27b8_2[] = {&d1b273c, &d1b2788};

ControlList controlList1b27c0 = {2, items1b27b8_2};

ControlDescription d1b27c8 = {{0, 0x274e, 0, 0, 0, 300, 26, 0},
    &controlList1b27c0, Size(sizeof(controlList1b27c0)), nullptr, 0};

TextData textData1b27f8 = {0x274f, &font1a7928};

ControlDescription d1b2800 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b27f8, Size(sizeof(textData1b27f8)), nullptr, 0};

FrameData frameData1b2830 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b284c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2830, Size(sizeof(frameData1b2830)), nullptr, 0};

const void* items1b287c_2[] = {&d1b2800, &d1b284c};

ControlList controlList1b2884 = {2, items1b287c_2};

ControlDescription d1b288c = {{0, 0x274f, 0, 0, 0, 300, 26, 0},
    &controlList1b2884, Size(sizeof(controlList1b2884)), nullptr, 0};

TextData textData1b28bc = {0x2750, &font1a7928};

ControlDescription d1b28c4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b28bc, Size(sizeof(textData1b28bc)), nullptr, 0};

FrameData frameData1b28f4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2910 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b28f4, Size(sizeof(frameData1b28f4)), nullptr, 0};

const void* items1b2940_2[] = {&d1b28c4, &d1b2910};

ControlList controlList1b2948 = {2, items1b2940_2};

ControlDescription d1b2950 = {{0, 0x2750, 0, 0, 0, 300, 26, 0},
    &controlList1b2948, Size(sizeof(controlList1b2948)), nullptr, 0};

TextData textData1b2980 = {0x2751, &font1a7928};

ControlDescription d1b2988 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2980, Size(sizeof(textData1b2980)), nullptr, 0};

FrameData frameData1b29b8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b29d4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b29b8, Size(sizeof(frameData1b29b8)), nullptr, 0};

const void* items1b2a04_2[] = {&d1b2988, &d1b29d4};

ControlList controlList1b2a0c = {2, items1b2a04_2};

ControlDescription d1b2a14 = {{0, 0x2751, 0, 0, 0, 300, 26, 0},
    &controlList1b2a0c, Size(sizeof(controlList1b2a0c)), nullptr, 0};

TextData textData1b2a44 = {0x2752, &font1a7928};

ControlDescription d1b2a4c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2a44, Size(sizeof(textData1b2a44)), nullptr, 0};

FrameData frameData1b2a7c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2a98 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2a7c, Size(sizeof(frameData1b2a7c)), nullptr, 0};

const void* items1b2ac8_2[] = {&d1b2a4c, &d1b2a98};

ControlList controlList1b2ad0 = {2, items1b2ac8_2};

ControlDescription d1b2ad8 = {{0, 0x2752, 0, 0, 0, 300, 26, 0},
    &controlList1b2ad0, Size(sizeof(controlList1b2ad0)), nullptr, 0};

TextData textData1b2b08 = {0x2753, &font1a7928};

ControlDescription d1b2b10 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2b08, Size(sizeof(textData1b2b08)), nullptr, 0};

FrameData frameData1b2b40 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2b5c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2b40, Size(sizeof(frameData1b2b40)), nullptr, 0};

const void* items1b2b8c_2[] = {&d1b2b10, &d1b2b5c};

ControlList controlList1b2b94 = {2, items1b2b8c_2};

ControlDescription d1b2b9c = {{0, 0x2753, 0, 0, 0, 300, 26, 0},
    &controlList1b2b94, Size(sizeof(controlList1b2b94)), nullptr, 0};

TextData textData1b2bcc = {0x2754, &font1a7928};

ControlDescription d1b2bd4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2bcc, Size(sizeof(textData1b2bcc)), nullptr, 0};

FrameData frameData1b2c04 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2c20 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2c04, Size(sizeof(frameData1b2c04)), nullptr, 0};

const void* items1b2c50_2[] = {&d1b2bd4, &d1b2c20};

ControlList controlList1b2c58 = {2, items1b2c50_2};

ControlDescription d1b2c60 = {{0, 0x2754, 0, 0, 0, 300, 26, 0},
    &controlList1b2c58, Size(sizeof(controlList1b2c58)), nullptr, 0};

TextData textData1b2c90 = {0x2755, &font1a7928};

ControlDescription d1b2c98 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2c90, Size(sizeof(textData1b2c90)), nullptr, 0};

FrameData frameData1b2cc8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2ce4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2cc8, Size(sizeof(frameData1b2cc8)), nullptr, 0};

const void* items1b2d14_2[] = {&d1b2c98, &d1b2ce4};

ControlList controlList1b2d1c = {2, items1b2d14_2};

ControlDescription d1b2d24 = {{0, 0x2755, 0, 0, 0, 300, 26, 0},
    &controlList1b2d1c, Size(sizeof(controlList1b2d1c)), nullptr, 0};

TextData textData1b2d54 = {0x2756, &font1a7928};

ControlDescription d1b2d5c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2d54, Size(sizeof(textData1b2d54)), nullptr, 0};

FrameData frameData1b2d8c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2da8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2d8c, Size(sizeof(frameData1b2d8c)), nullptr, 0};

const void* items1b2dd8_2[] = {&d1b2d5c, &d1b2da8};

ControlList controlList1b2de0 = {2, items1b2dd8_2};

ControlDescription d1b2de8 = {{0, 0x2756, 0, 0, 0, 300, 26, 0},
    &controlList1b2de0, Size(sizeof(controlList1b2de0)), nullptr, 0};

TextData textData1b2e18 = {0x2757, &font1a7928};

ControlDescription d1b2e20 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2e18, Size(sizeof(textData1b2e18)), nullptr, 0};

FrameData frameData1b2e50 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2e6c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2e50, Size(sizeof(frameData1b2e50)), nullptr, 0};

const void* items1b2e9c_2[] = {&d1b2e20, &d1b2e6c};

ControlList controlList1b2ea4 = {2, items1b2e9c_2};

ControlDescription d1b2eac = {{0, 0x2757, 0, 0, 0, 300, 26, 0},
    &controlList1b2ea4, Size(sizeof(controlList1b2ea4)), nullptr, 0};

TextData textData1b2edc = {0x2758, &font1a7928};

ControlDescription d1b2ee4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2edc, Size(sizeof(textData1b2edc)), nullptr, 0};

FrameData frameData1b2f14 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2f30 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2f14, Size(sizeof(frameData1b2f14)), nullptr, 0};

const void* items1b2f60_2[] = {&d1b2ee4, &d1b2f30};

ControlList controlList1b2f68 = {2, items1b2f60_2};

ControlDescription d1b2f70 = {{0, 0x2758, 0, 0, 0, 300, 26, 0},
    &controlList1b2f68, Size(sizeof(controlList1b2f68)), nullptr, 0};

TextData textData1b2fa0 = {0x2759, &font1a7928};

ControlDescription d1b2fa8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b2fa0, Size(sizeof(textData1b2fa0)), nullptr, 0};

FrameData frameData1b2fd8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b2ff4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b2fd8, Size(sizeof(frameData1b2fd8)), nullptr, 0};

const void* items1b3024_2[] = {&d1b2fa8, &d1b2ff4};

ControlList controlList1b302c = {2, items1b3024_2};

ControlDescription d1b3034 = {{0, 0x2759, 0, 0, 0, 300, 26, 0},
    &controlList1b302c, Size(sizeof(controlList1b302c)), nullptr, 0};

TextData textData1b3064 = {0x275a, &font1a7928};

ControlDescription d1b306c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3064, Size(sizeof(textData1b3064)), nullptr, 0};

FrameData frameData1b309c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b30b8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b309c, Size(sizeof(frameData1b309c)), nullptr, 0};

const void* items1b30e8_2[] = {&d1b306c, &d1b30b8};

ControlList controlList1b30f0 = {2, items1b30e8_2};

ControlDescription d1b30f8 = {{0, 0x275a, 0, 0, 0, 300, 26, 0},
    &controlList1b30f0, Size(sizeof(controlList1b30f0)), nullptr, 0};

const void* items1b3198_75[] = {&d1af850, &d1af914, &d1af9d8, &d1afa9c, &d1afb60, &d1afc24, &d1afce8, &d1afdac, &d1afe70, &d1aff34, &d1afff8, &d1b00bc, &d1b0180, &d1b0244, &d1b0308, &d1b03cc, &d1b0490, &d1b0554, &d1b0618, &d1b06dc, &d1b07a0, &d1b0864, &d1b0928, &d1b09ec, &d1b0ab0, &d1b0b74, &d1b0c38, &d1b0cfc, &d1b0dc0, &d1b0e84, &d1b0f48, &d1b100c, &d1b10d0, &d1b1194, &d1b1258, &d1b131c, &d1b13e0, &d1b14a4, &d1b1568, &d1b162c, &d1b16f0, &d1b17b4, &d1b1878, &d1b193c, &d1b1a00, &d1b1ac4, &d1b1b88, &d1b1c4c, &d1b1d10, &d1b1dd4, &d1b1e98, &d1b1f5c, &d1b2020, &d1b20e4, &d1b21a8, &d1b226c, &d1b2330, &d1b23f4, &d1b24b8, &d1b257c, &d1b2640, &d1b2704, &d1b27c8, &d1b288c, &d1b2950, &d1b2a14, &d1b2ad8, &d1b2b9c, &d1b2c60, &d1b2d24, &d1b2de8, &d1b2eac, &d1b2f70, &d1b3034, &d1b30f8};

ListData listData1b32c4 = {{75, items1b3198_75}, &d1a84c4};

ControlDescription d1b32d0 = {{2, 1, 0, 10, 45, 435, 195, 0},
    &listData1b32c4, Size(sizeof(listData1b32c4)), nullptr, 0};

const void* items1b3300_3[] = {&d1b3130, &d1b3168, &d1b32d0};

ControlList controlList1b330c = {3, items1b3300_3};

}  // namespace

extern "C" ControlDescription TimeZoneValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 509, 225, 0},
     &controlList1b330c, Size(sizeof(controlList1b330c)), nullptr, 0}};

namespace {

TextData textData1b34cc = {0x1004, &font1a79dc};

ControlDescription d1b34d4 = {{1, 0, 0, 40, 40, 200, 35, 0},
    &textData1b34cc, Size(sizeof(textData1b34cc)), nullptr, 0};

TextData textData1b3504 = {0x1004, &font1a79b8};

ControlDescription d1b350c = {{1, 2, 0, 255, 40, 115, 35, 0},
    &textData1b3504, Size(sizeof(textData1b3504)), nullptr, 0};

FontDescription font1a7b68 = {0xe, 1, 0x4e2c, colour::kText, 0, 1, 1, 6, 0};

TextData textData1b3344 = {0x1005, &font1a7b68};

ControlDescription d1b334c = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b3344, Size(sizeof(textData1b3344)), nullptr, 0};

FrameData frameData1b337c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3398 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b337c, Size(sizeof(frameData1b337c)), nullptr, 0};

const void* items1b33c8_2[] = {&d1b334c, &d1b3398};

ControlList controlList1b33d0 = {2, items1b33c8_2};

ControlDescription d1b33d8 = {{0, 0x1005, 0, 0, 0, 300, 35, 0},
    &controlList1b33d0, Size(sizeof(controlList1b33d0)), nullptr, 0};

TextData textData1b3408 = {0x1006, &font1a7b68};

ControlDescription d1b3410 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b3408, Size(sizeof(textData1b3408)), nullptr, 0};

FrameData frameData1b3440 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b345c = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b3440, Size(sizeof(frameData1b3440)), nullptr, 0};

const void* items1b348c_2[] = {&d1b3410, &d1b345c};

ControlList controlList1b3494 = {2, items1b348c_2};

ControlDescription d1b349c = {{0, 0x1006, 0, 0, 0, 300, 35, 0},
    &controlList1b3494, Size(sizeof(controlList1b3494)), nullptr, 0};

const void* items1b353c_2[] = {&d1b33d8, &d1b349c};

ListData listData1b3544 = {{2, items1b353c_2}, &d1a8510};

ControlDescription d1b3550 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b3544, Size(sizeof(listData1b3544)), nullptr, 0};

const void* items1b3580_3[] = {&d1b34d4, &d1b350c, &d1b3550};

ControlList controlList1b358c = {3, items1b3580_3};

}  // namespace

extern "C" ControlDescription UseDaylightSavings_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b358c, Size(sizeof(controlList1b358c)), nullptr, 0}};

namespace {

TextData textData1b374c = {0x1036, &font1a79dc};

ControlDescription d1b3754 = {{1, 0, 0, 40, 40, 200, 35, 0},
    &textData1b374c, Size(sizeof(textData1b374c)), nullptr, 0};

TextData textData1b3784 = {0x1036, &font1a79b8};

ControlDescription d1b378c = {{1, 2, 0, 255, 40, 115, 35, 0},
    &textData1b3784, Size(sizeof(textData1b3784)), nullptr, 0};

TextData textData1b35c4 = {0x1037, &font1a7b68};

ControlDescription d1b35cc = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b35c4, Size(sizeof(textData1b35c4)), nullptr, 0};

FrameData frameData1b35fc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3618 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b35fc, Size(sizeof(frameData1b35fc)), nullptr, 0};

const void* items1b3648_2[] = {&d1b35cc, &d1b3618};

ControlList controlList1b3650 = {2, items1b3648_2};

ControlDescription d1b3658 = {{0, 0x1037, 0, 0, 0, 300, 35, 0},
    &controlList1b3650, Size(sizeof(controlList1b3650)), nullptr, 0};

TextData textData1b3688 = {0x1038, &font1a7b68};

ControlDescription d1b3690 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b3688, Size(sizeof(textData1b3688)), nullptr, 0};

FrameData frameData1b36c0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b36dc = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b36c0, Size(sizeof(frameData1b36c0)), nullptr, 0};

const void* items1b370c_2[] = {&d1b3690, &d1b36dc};

ControlList controlList1b3714 = {2, items1b370c_2};

ControlDescription d1b371c = {{0, 0x1038, 0, 0, 0, 300, 35, 0},
    &controlList1b3714, Size(sizeof(controlList1b3714)), nullptr, 0};

const void* items1b37bc_2[] = {&d1b3658, &d1b371c};

ListData listData1b37c4 = {{2, items1b37bc_2}, &d1a8510};

ControlDescription d1b37d0 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b37c4, Size(sizeof(listData1b37c4)), nullptr, 0};

const void* items1b3800_3[] = {&d1b3754, &d1b378c, &d1b37d0};

ControlList controlList1b380c = {3, items1b3800_3};

}  // namespace

extern "C" ControlDescription AutoLogonValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b380c, Size(sizeof(controlList1b380c)), nullptr, 0}};

namespace {

TextData textData1b3fec = {0x1078, &font1a79dc};

ControlDescription d1b3ff4 = {{1, 0, 0, 10, 10, 155, 30, 0},
    &textData1b3fec, Size(sizeof(textData1b3fec)), nullptr, 0};

TextData textData1b4024 = {0x1078, &font1a79b8};

ControlDescription d1b402c = {{1, 2, 0, 185, 10, 240, 30, 0},
    &textData1b4024, Size(sizeof(textData1b4024)), nullptr, 0};

TextData textData1b3844 = {0x1071, &font1a7928};

ControlDescription d1b384c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3844, Size(sizeof(textData1b3844)), nullptr, 0};

FrameData frameData1b387c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3898 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b387c, Size(sizeof(frameData1b387c)), nullptr, 0};

const void* items1b38c8_2[] = {&d1b384c, &d1b3898};

ControlList controlList1b38d0 = {2, items1b38c8_2};

ControlDescription d1b38d8 = {{0, 0xa, 0, 0, 0, 300, 26, 0},
    &controlList1b38d0, Size(sizeof(controlList1b38d0)), nullptr, 0};

TextData textData1b3908 = {0x1068, &font1a7928};

ControlDescription d1b3910 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3908, Size(sizeof(textData1b3908)), nullptr, 0};

FrameData frameData1b3940 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b395c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3940, Size(sizeof(frameData1b3940)), nullptr, 0};

const void* items1b398c_2[] = {&d1b3910, &d1b395c};

ControlList controlList1b3994 = {2, items1b398c_2};

ControlDescription d1b399c = {{0, 1, 0, 0, 0, 300, 26, 0},
    &controlList1b3994, Size(sizeof(controlList1b3994)), nullptr, 0};

TextData textData1b39cc = {0x1069, &font1a7928};

ControlDescription d1b39d4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b39cc, Size(sizeof(textData1b39cc)), nullptr, 0};

FrameData frameData1b3a04 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3a20 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3a04, Size(sizeof(frameData1b3a04)), nullptr, 0};

const void* items1b3a50_2[] = {&d1b39d4, &d1b3a20};

ControlList controlList1b3a58 = {2, items1b3a50_2};

ControlDescription d1b3a60 = {{0, 2, 0, 0, 0, 300, 26, 0},
    &controlList1b3a58, Size(sizeof(controlList1b3a58)), nullptr, 0};

TextData textData1b3a90 = {0x106a, &font1a7928};

ControlDescription d1b3a98 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3a90, Size(sizeof(textData1b3a90)), nullptr, 0};

FrameData frameData1b3ac8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3ae4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3ac8, Size(sizeof(frameData1b3ac8)), nullptr, 0};

const void* items1b3b14_2[] = {&d1b3a98, &d1b3ae4};

ControlList controlList1b3b1c = {2, items1b3b14_2};

ControlDescription d1b3b24 = {{0, 3, 0, 0, 0, 300, 26, 0},
    &controlList1b3b1c, Size(sizeof(controlList1b3b1c)), nullptr, 0};

TextData textData1b3b54 = {0x106b, &font1a7928};

ControlDescription d1b3b5c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3b54, Size(sizeof(textData1b3b54)), nullptr, 0};

FrameData frameData1b3b8c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3ba8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3b8c, Size(sizeof(frameData1b3b8c)), nullptr, 0};

const void* items1b3bd8_2[] = {&d1b3b5c, &d1b3ba8};

ControlList controlList1b3be0 = {2, items1b3bd8_2};

ControlDescription d1b3be8 = {{0, 4, 0, 0, 0, 300, 26, 0},
    &controlList1b3be0, Size(sizeof(controlList1b3be0)), nullptr, 0};

TextData textData1b3c18 = {0x106c, &font1a7928};

ControlDescription d1b3c20 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3c18, Size(sizeof(textData1b3c18)), nullptr, 0};

FrameData frameData1b3c50 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3c6c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3c50, Size(sizeof(frameData1b3c50)), nullptr, 0};

const void* items1b3c9c_2[] = {&d1b3c20, &d1b3c6c};

ControlList controlList1b3ca4 = {2, items1b3c9c_2};

ControlDescription d1b3cac = {{0, 5, 0, 0, 0, 300, 26, 0},
    &controlList1b3ca4, Size(sizeof(controlList1b3ca4)), nullptr, 0};

TextData textData1b3cdc = {0x106d, &font1a7928};

ControlDescription d1b3ce4 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3cdc, Size(sizeof(textData1b3cdc)), nullptr, 0};

FrameData frameData1b3d14 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3d30 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3d14, Size(sizeof(frameData1b3d14)), nullptr, 0};

const void* items1b3d60_2[] = {&d1b3ce4, &d1b3d30};

ControlList controlList1b3d68 = {2, items1b3d60_2};

ControlDescription d1b3d70 = {{0, 6, 0, 0, 0, 300, 26, 0},
    &controlList1b3d68, Size(sizeof(controlList1b3d68)), nullptr, 0};

TextData textData1b3da0 = {0x106e, &font1a7928};

ControlDescription d1b3da8 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3da0, Size(sizeof(textData1b3da0)), nullptr, 0};

FrameData frameData1b3dd8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3df4 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3dd8, Size(sizeof(frameData1b3dd8)), nullptr, 0};

const void* items1b3e24_2[] = {&d1b3da8, &d1b3df4};

ControlList controlList1b3e2c = {2, items1b3e24_2};

ControlDescription d1b3e34 = {{0, 7, 0, 0, 0, 300, 26, 0},
    &controlList1b3e2c, Size(sizeof(controlList1b3e2c)), nullptr, 0};

TextData textData1b3e64 = {0x106f, &font1a7928};

ControlDescription d1b3e6c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3e64, Size(sizeof(textData1b3e64)), nullptr, 0};

FrameData frameData1b3e9c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3eb8 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3e9c, Size(sizeof(frameData1b3e9c)), nullptr, 0};

const void* items1b3ee8_2[] = {&d1b3e6c, &d1b3eb8};

ControlList controlList1b3ef0 = {2, items1b3ee8_2};

ControlDescription d1b3ef8 = {{0, 8, 0, 0, 0, 300, 26, 0},
    &controlList1b3ef0, Size(sizeof(controlList1b3ef0)), nullptr, 0};

TextData textData1b3f28 = {0x1070, &font1a7928};

ControlDescription d1b3f30 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b3f28, Size(sizeof(textData1b3f28)), nullptr, 0};

FrameData frameData1b3f60 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b3f7c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b3f60, Size(sizeof(frameData1b3f60)), nullptr, 0};

const void* items1b3fac_2[] = {&d1b3f30, &d1b3f7c};

ControlList controlList1b3fb4 = {2, items1b3fac_2};

ControlDescription d1b3fbc = {{0, 9, 0, 0, 0, 300, 26, 0},
    &controlList1b3fb4, Size(sizeof(controlList1b3fb4)), nullptr, 0};

const void* items1b405c_10[] = {&d1b38d8, &d1b399c, &d1b3a60, &d1b3b24, &d1b3be8, &d1b3cac, &d1b3d70, &d1b3e34, &d1b3ef8, &d1b3fbc};

ListData listData1b4084 = {{10, items1b405c_10}, &d1a84c4};

ControlDescription d1b4090 = {{2, 1, 0, 10, 45, 435, 195, 0},
    &listData1b4084, Size(sizeof(listData1b4084)), nullptr, 0};

const void* items1b40c0_3[] = {&d1b3ff4, &d1b402c, &d1b4090};

ControlList controlList1b40cc = {3, items1b40c0_3};

}  // namespace

extern "C" ControlDescription LanguageValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b40cc, Size(sizeof(controlList1b40cc)), nullptr, 0}};

namespace {

TextData textData1b428c = {0x1088, &font1a79dc};

ControlDescription d1b4294 = {{1, 0, 0, 10, 10, 190, 30, 0},
    &textData1b428c, Size(sizeof(textData1b428c)), nullptr, 0};

TextData textData1b42c4 = {0x1088, &font1a79b8};

ControlDescription d1b42cc = {{1, 2, 0, 215, 10, 240, 30, 0},
    &textData1b42c4, Size(sizeof(textData1b42c4)), nullptr, 0};

TextData textData1b4104 = {0x1086, &font1a7928};

ControlDescription d1b410c = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b4104, Size(sizeof(textData1b4104)), nullptr, 0};

FrameData frameData1b413c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4158 = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b413c, Size(sizeof(frameData1b413c)), nullptr, 0};

const void* items1b4188_2[] = {&d1b410c, &d1b4158};

ControlList controlList1b4190 = {2, items1b4188_2};

ControlDescription d1b4198 = {{0, 0x1086, 0, 0, 0, 300, 26, 0},
    &controlList1b4190, Size(sizeof(controlList1b4190)), nullptr, 0};

TextData textData1b41c8 = {0x1087, &font1a7928};

ControlDescription d1b41d0 = {{1, 1, 0, 2, 3, 298, 23, 0},
    &textData1b41c8, Size(sizeof(textData1b41c8)), nullptr, 0};

FrameData frameData1b4200 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b421c = {{6, 3, 0, 0, 0, 300, 26, 0},
    &frameData1b4200, Size(sizeof(frameData1b4200)), nullptr, 0};

const void* items1b424c_2[] = {&d1b41d0, &d1b421c};

ControlList controlList1b4254 = {2, items1b424c_2};

ControlDescription d1b425c = {{0, 0x1087, 0, 0, 0, 300, 26, 0},
    &controlList1b4254, Size(sizeof(controlList1b4254)), nullptr, 0};

const void* items1b42fc_2[] = {&d1b4198, &d1b425c};

ListData listData1b4304 = {{2, items1b42fc_2}, &d1a84c4};

ControlDescription d1b4310 = {{2, 1, 0, 10, 45, 435, 195, 0},
    &listData1b4304, Size(sizeof(listData1b4304)), nullptr, 0};

const void* items1b4340_3[] = {&d1b4294, &d1b42cc, &d1b4310};

ControlList controlList1b434c = {3, items1b4340_3};

}  // namespace

extern "C" ControlDescription LauncherLanguageValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b434c, Size(sizeof(controlList1b434c)), nullptr, 0}};

namespace {

TextData textData1b450c = {0x1091, &font1a79dc};

ControlDescription d1b4514 = {{1, 0, 0, 40, 40, 200, 35, 0},
    &textData1b450c, Size(sizeof(textData1b450c)), nullptr, 0};

TextData textData1b4544 = {0x1091, &font1a79b8};

ControlDescription d1b454c = {{1, 2, 0, 255, 40, 115, 35, 0},
    &textData1b4544, Size(sizeof(textData1b4544)), nullptr, 0};

TextData textData1b4384 = {0x1092, &font1a7b68};

ControlDescription d1b438c = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b4384, Size(sizeof(textData1b4384)), nullptr, 0};

FrameData frameData1b43bc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b43d8 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b43bc, Size(sizeof(frameData1b43bc)), nullptr, 0};

const void* items1b4408_2[] = {&d1b438c, &d1b43d8};

ControlList controlList1b4410 = {2, items1b4408_2};

ControlDescription d1b4418 = {{0, 0x1092, 0, 0, 0, 300, 35, 0},
    &controlList1b4410, Size(sizeof(controlList1b4410)), nullptr, 0};

TextData textData1b4448 = {0x1093, &font1a7b68};

ControlDescription d1b4450 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b4448, Size(sizeof(textData1b4448)), nullptr, 0};

FrameData frameData1b4480 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b449c = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b4480, Size(sizeof(frameData1b4480)), nullptr, 0};

const void* items1b44cc_2[] = {&d1b4450, &d1b449c};

ControlList controlList1b44d4 = {2, items1b44cc_2};

ControlDescription d1b44dc = {{0, 0x1093, 0, 0, 0, 300, 35, 0},
    &controlList1b44d4, Size(sizeof(controlList1b44d4)), nullptr, 0};

const void* items1b457c_2[] = {&d1b4418, &d1b44dc};

ListData listData1b4584 = {{2, items1b457c_2}, &d1a8510};

ControlDescription d1b4590 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b4584, Size(sizeof(listData1b4584)), nullptr, 0};

const void* items1b45c0_3[] = {&d1b4514, &d1b454c, &d1b4590};

ControlList controlList1b45cc = {3, items1b45c0_3};

}  // namespace

extern "C" ControlDescription LauncherViewValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b45cc, Size(sizeof(controlList1b45cc)), nullptr, 0}};

namespace {

TextData textData1b4850 = {0x10cc, &font1a79dc};

ControlDescription d1b4858 = {{1, 0, 0, 0, 40, 235, 35, 0},
    &textData1b4850, Size(sizeof(textData1b4850)), nullptr, 0};

TextData textData1b4888 = {0x10cc, &font1a79b8};

ControlDescription d1b4890 = {{1, 2, 0, 250, 40, 185, 35, 0},
    &textData1b4888, Size(sizeof(textData1b4888)), nullptr, 0};

TextData textData1b4604 = {0x10ce, &font1a7b68};

ControlDescription d1b460c = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b4604, Size(sizeof(textData1b4604)), nullptr, 0};

FrameData frameData1b463c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4658 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b463c, Size(sizeof(frameData1b463c)), nullptr, 0};

const void* items1b4688_2[] = {&d1b460c, &d1b4658};

ControlList controlList1b4690 = {2, items1b4688_2};

ControlDescription d1b4698 = {{0, 1, 0, 0, 0, 300, 35, 0},
    &controlList1b4690, Size(sizeof(controlList1b4690)), nullptr, 0};

TextData textData1b46c8 = {0x10d0, &font1a7b68};

ControlDescription d1b46d0 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b46c8, Size(sizeof(textData1b46c8)), nullptr, 0};

FrameData frameData1b4700 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b471c = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b4700, Size(sizeof(frameData1b4700)), nullptr, 0};

const void* items1b474c_2[] = {&d1b46d0, &d1b471c};

ControlList controlList1b4754 = {2, items1b474c_2};

ControlDescription d1b475c = {{0, 2, 0, 0, 0, 300, 35, 0},
    &controlList1b4754, Size(sizeof(controlList1b4754)), nullptr, 0};

TextData textData1b478c = {0x10d1, &font1a7b68};

ControlDescription d1b4794 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b478c, Size(sizeof(textData1b478c)), nullptr, 0};

FrameData frameData1b47c4 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b47e0 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b47c4, Size(sizeof(frameData1b47c4)), nullptr, 0};

const void* items1b4810_2[] = {&d1b4794, &d1b47e0};

ControlList controlList1b4818 = {2, items1b4810_2};

ControlDescription d1b4820 = {{0, 4, 0, 0, 0, 300, 35, 0},
    &controlList1b4818, Size(sizeof(controlList1b4818)), nullptr, 0};

const void* items1b48c0_3[] = {&d1b4698, &d1b475c, &d1b4820};

ListData listData1b48cc = {{3, items1b48c0_3}, &d1a8510};

ControlDescription d1b48d8 = {{2, 1, 0, 40, 90, 350, 200, 0},
    &listData1b48cc, Size(sizeof(listData1b48cc)), nullptr, 0};

const void* items1b4908_3[] = {&d1b4858, &d1b4890, &d1b48d8};

ControlList controlList1b4914 = {3, items1b4908_3};

}  // namespace

extern "C" ControlDescription GameRegionValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b4914, Size(sizeof(controlList1b4914)), nullptr, 0}};

namespace {

TextData textData1b4b98 = {0x10fe, &font1a79dc};

ControlDescription d1b4ba0 = {{1, 0, 0, 0, 40, 240, 35, 0},
    &textData1b4b98, Size(sizeof(textData1b4b98)), nullptr, 0};

TextData textData1b4bd0 = {0x10fe, &font1a79b8};

ControlDescription d1b4bd8 = {{1, 2, 0, 255, 40, 185, 35, 0},
    &textData1b4bd0, Size(sizeof(textData1b4bd0)), nullptr, 0};

TextData textData1b494c = {0x1100, &font1a7b68};

ControlDescription d1b4954 = {{1, 1, 0, 2, 5, 148, 30, 0},
    &textData1b494c, Size(sizeof(textData1b494c)), nullptr, 0};

FrameData frameData1b4984 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b49a0 = {{6, 3, 0, 0, 0, 150, 35, 0},
    &frameData1b4984, Size(sizeof(frameData1b4984)), nullptr, 0};

const void* items1b49d0_2[] = {&d1b4954, &d1b49a0};

ControlList controlList1b49d8 = {2, items1b49d0_2};

ControlDescription d1b49e0 = {{0, 0x1100, 0, 0, 0, 150, 35, 0},
    &controlList1b49d8, Size(sizeof(controlList1b49d8)), nullptr, 0};

TextData textData1b4a10 = {0x1101, &font1a7b68};

ControlDescription d1b4a18 = {{1, 1, 0, 2, 5, 148, 30, 0},
    &textData1b4a10, Size(sizeof(textData1b4a10)), nullptr, 0};

FrameData frameData1b4a48 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4a64 = {{6, 3, 0, 0, 0, 150, 35, 0},
    &frameData1b4a48, Size(sizeof(frameData1b4a48)), nullptr, 0};

const void* items1b4a94_2[] = {&d1b4a18, &d1b4a64};

ControlList controlList1b4a9c = {2, items1b4a94_2};

ControlDescription d1b4aa4 = {{0, 0x1101, 0, 0, 0, 150, 35, 0},
    &controlList1b4a9c, Size(sizeof(controlList1b4a9c)), nullptr, 0};

TextData textData1b4ad4 = {0x1102, &font1a7b68};

ControlDescription d1b4adc = {{1, 1, 0, 2, 5, 148, 30, 0},
    &textData1b4ad4, Size(sizeof(textData1b4ad4)), nullptr, 0};

FrameData frameData1b4b0c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4b28 = {{6, 3, 0, 0, 0, 150, 35, 0},
    &frameData1b4b0c, Size(sizeof(frameData1b4b0c)), nullptr, 0};

const void* items1b4b58_2[] = {&d1b4adc, &d1b4b28};

ControlList controlList1b4b60 = {2, items1b4b58_2};

ControlDescription d1b4b68 = {{0, 0x1102, 0, 0, 0, 150, 35, 0},
    &controlList1b4b60, Size(sizeof(controlList1b4b60)), nullptr, 0};

const void* items1b4c08_3[] = {&d1b49e0, &d1b4aa4, &d1b4b68};

ListData listData1b4c14 = {{3, items1b4c08_3}, &d1a8510};

ControlDescription d1b4c20 = {{2, 1, 0, 40, 90, 350, 200, 0},
    &listData1b4c14, Size(sizeof(listData1b4c14)), nullptr, 0};

const void* items1b4c50_3[] = {&d1b4ba0, &d1b4bd8, &d1b4c20};

ControlList controlList1b4c5c = {3, items1b4c50_3};

}  // namespace

extern "C" ControlDescription AvRegionValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b4c5c, Size(sizeof(controlList1b4c5c)), nullptr, 0}};

namespace {

TextData textData1b4ee0 = {0x1113, &font1a79dc};

ControlDescription d1b4ee8 = {{1, 0, 0, 0, 40, 225, 35, 0},
    &textData1b4ee0, Size(sizeof(textData1b4ee0)), nullptr, 0};

TextData textData1b4f18 = {0x1113, &font1a79b8};

ControlDescription d1b4f20 = {{1, 2, 0, 235, 40, 185, 35, 0},
    &textData1b4f18, Size(sizeof(textData1b4f18)), nullptr, 0};

TextData textData1b4c94 = {0x1110, &font1a7b68};

ControlDescription d1b4c9c = {{1, 1, 0, 2, 5, 148, 30, 0},
    &textData1b4c94, Size(sizeof(textData1b4c94)), nullptr, 0};

FrameData frameData1b4ccc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4ce8 = {{6, 3, 0, 0, 0, 150, 35, 0},
    &frameData1b4ccc, Size(sizeof(frameData1b4ccc)), nullptr, 0};

const void* items1b4d18_2[] = {&d1b4c9c, &d1b4ce8};

ControlList controlList1b4d20 = {2, items1b4d18_2};

ControlDescription d1b4d28 = {{0, 0x1110, 0, 0, 0, 150, 35, 0},
    &controlList1b4d20, Size(sizeof(controlList1b4d20)), nullptr, 0};

TextData textData1b4d58 = {0x1111, &font1a7b68};

ControlDescription d1b4d60 = {{1, 1, 0, 2, 5, 148, 30, 0},
    &textData1b4d58, Size(sizeof(textData1b4d58)), nullptr, 0};

FrameData frameData1b4d90 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4dac = {{6, 3, 0, 0, 0, 150, 35, 0},
    &frameData1b4d90, Size(sizeof(frameData1b4d90)), nullptr, 0};

const void* items1b4ddc_2[] = {&d1b4d60, &d1b4dac};

ControlList controlList1b4de4 = {2, items1b4ddc_2};

ControlDescription d1b4dec = {{0, 0x1111, 0, 0, 0, 150, 35, 0},
    &controlList1b4de4, Size(sizeof(controlList1b4de4)), nullptr, 0};

TextData textData1b4e1c = {0x1112, &font1a7b68};

ControlDescription d1b4e24 = {{1, 1, 0, 2, 5, 148, 30, 0},
    &textData1b4e1c, Size(sizeof(textData1b4e1c)), nullptr, 0};

FrameData frameData1b4e54 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b4e70 = {{6, 3, 0, 0, 0, 150, 35, 0},
    &frameData1b4e54, Size(sizeof(frameData1b4e54)), nullptr, 0};

const void* items1b4ea0_2[] = {&d1b4e24, &d1b4e70};

ControlList controlList1b4ea8 = {2, items1b4ea0_2};

ControlDescription d1b4eb0 = {{0, 0x1112, 0, 0, 0, 150, 35, 0},
    &controlList1b4ea8, Size(sizeof(controlList1b4ea8)), nullptr, 0};

const void* items1b4f50_3[] = {&d1b4d28, &d1b4dec, &d1b4eb0};

ListData listData1b4f5c = {{3, items1b4f50_3}, &d1a8510};

ControlDescription d1b4f68 = {{2, 1, 0, 40, 90, 350, 200, 0},
    &listData1b4f5c, Size(sizeof(listData1b4f5c)), nullptr, 0};

const void* items1b4f98_3[] = {&d1b4ee8, &d1b4f20, &d1b4f68};

ControlList controlList1b4fa4 = {3, items1b4f98_3};

}  // namespace

extern "C" ControlDescription ScreenFormatValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b4fa4, Size(sizeof(controlList1b4fa4)), nullptr, 0}};

namespace {

TextData textData1b5164 = {0x110c, &font1a79dc};

ControlDescription d1b516c = {{1, 0, 0, 0, 40, 205, 35, 0},
    &textData1b5164, Size(sizeof(textData1b5164)), nullptr, 0};

TextData textData1b519c = {0x110c, &font1a79b8};

ControlDescription d1b51a4 = {{1, 2, 0, 215, 40, 115, 35, 0},
    &textData1b519c, Size(sizeof(textData1b519c)), nullptr, 0};

TextData textData1b4fdc = {0x1114, &font1a7b68};

ControlDescription d1b4fe4 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b4fdc, Size(sizeof(textData1b4fdc)), nullptr, 0};

FrameData frameData1b5014 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5030 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5014, Size(sizeof(frameData1b5014)), nullptr, 0};

const void* items1b5060_2[] = {&d1b4fe4, &d1b5030};

ControlList controlList1b5068 = {2, items1b5060_2};

ControlDescription d1b5070 = {{0, 0x1114, 0, 0, 0, 300, 35, 0},
    &controlList1b5068, Size(sizeof(controlList1b5068)), nullptr, 0};

TextData textData1b50a0 = {0x1115, &font1a7b68};

ControlDescription d1b50a8 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b50a0, Size(sizeof(textData1b50a0)), nullptr, 0};

FrameData frameData1b50d8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b50f4 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b50d8, Size(sizeof(frameData1b50d8)), nullptr, 0};

const void* items1b5124_2[] = {&d1b50a8, &d1b50f4};

ControlList controlList1b512c = {2, items1b5124_2};

ControlDescription d1b5134 = {{0, 0x1115, 0, 0, 0, 300, 35, 0},
    &controlList1b512c, Size(sizeof(controlList1b512c)), nullptr, 0};

const void* items1b51d4_2[] = {&d1b5070, &d1b5134};

ListData listData1b51dc = {{2, items1b51d4_2}, &d1a8510};

ControlDescription d1b51e8 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b51dc, Size(sizeof(listData1b51dc)), nullptr, 0};

const void* items1b5218_3[] = {&d1b516c, &d1b51a4, &d1b51e8};

ControlList controlList1b5224 = {3, items1b5218_3};

}  // namespace

extern "C" ControlDescription Enable480PValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b5224, Size(sizeof(controlList1b5224)), nullptr, 0}};

namespace {

TextData textData1b53e4 = {0x110d, &font1a79dc};

ControlDescription d1b53ec = {{1, 0, 0, 0, 40, 205, 35, 0},
    &textData1b53e4, Size(sizeof(textData1b53e4)), nullptr, 0};

TextData textData1b541c = {0x110d, &font1a79b8};

ControlDescription d1b5424 = {{1, 2, 0, 215, 40, 115, 35, 0},
    &textData1b541c, Size(sizeof(textData1b541c)), nullptr, 0};

TextData textData1b525c = {0x1114, &font1a7b68};

ControlDescription d1b5264 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b525c, Size(sizeof(textData1b525c)), nullptr, 0};

FrameData frameData1b5294 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b52b0 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5294, Size(sizeof(frameData1b5294)), nullptr, 0};

const void* items1b52e0_2[] = {&d1b5264, &d1b52b0};

ControlList controlList1b52e8 = {2, items1b52e0_2};

ControlDescription d1b52f0 = {{0, 0x1114, 0, 0, 0, 300, 35, 0},
    &controlList1b52e8, Size(sizeof(controlList1b52e8)), nullptr, 0};

TextData textData1b5320 = {0x1115, &font1a7b68};

ControlDescription d1b5328 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b5320, Size(sizeof(textData1b5320)), nullptr, 0};

FrameData frameData1b5358 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5374 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5358, Size(sizeof(frameData1b5358)), nullptr, 0};

const void* items1b53a4_2[] = {&d1b5328, &d1b5374};

ControlList controlList1b53ac = {2, items1b53a4_2};

ControlDescription d1b53b4 = {{0, 0x1115, 0, 0, 0, 300, 35, 0},
    &controlList1b53ac, Size(sizeof(controlList1b53ac)), nullptr, 0};

const void* items1b5454_2[] = {&d1b52f0, &d1b53b4};

ListData listData1b545c = {{2, items1b5454_2}, &d1a8510};

ControlDescription d1b5468 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b545c, Size(sizeof(listData1b545c)), nullptr, 0};

const void* items1b5498_3[] = {&d1b53ec, &d1b5424, &d1b5468};

ControlList controlList1b54a4 = {3, items1b5498_3};

}  // namespace

extern "C" ControlDescription Enable720PValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b54a4, Size(sizeof(controlList1b54a4)), nullptr, 0}};

namespace {

TextData textData1b5664 = {0x110e, &font1a79dc};

ControlDescription d1b566c = {{1, 0, 0, 0, 40, 205, 35, 0},
    &textData1b5664, Size(sizeof(textData1b5664)), nullptr, 0};

TextData textData1b569c = {0x110e, &font1a79b8};

ControlDescription d1b56a4 = {{1, 2, 0, 215, 40, 115, 35, 0},
    &textData1b569c, Size(sizeof(textData1b569c)), nullptr, 0};

TextData textData1b54dc = {0x1114, &font1a7b68};

ControlDescription d1b54e4 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b54dc, Size(sizeof(textData1b54dc)), nullptr, 0};

FrameData frameData1b5514 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5530 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5514, Size(sizeof(frameData1b5514)), nullptr, 0};

const void* items1b5560_2[] = {&d1b54e4, &d1b5530};

ControlList controlList1b5568 = {2, items1b5560_2};

ControlDescription d1b5570 = {{0, 0x1114, 0, 0, 0, 300, 35, 0},
    &controlList1b5568, Size(sizeof(controlList1b5568)), nullptr, 0};

TextData textData1b55a0 = {0x1115, &font1a7b68};

ControlDescription d1b55a8 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b55a0, Size(sizeof(textData1b55a0)), nullptr, 0};

FrameData frameData1b55d8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b55f4 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b55d8, Size(sizeof(frameData1b55d8)), nullptr, 0};

const void* items1b5624_2[] = {&d1b55a8, &d1b55f4};

ControlList controlList1b562c = {2, items1b5624_2};

ControlDescription d1b5634 = {{0, 0x1115, 0, 0, 0, 300, 35, 0},
    &controlList1b562c, Size(sizeof(controlList1b562c)), nullptr, 0};

const void* items1b56d4_2[] = {&d1b5570, &d1b5634};

ListData listData1b56dc = {{2, items1b56d4_2}, &d1a8510};

ControlDescription d1b56e8 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b56dc, Size(sizeof(listData1b56dc)), nullptr, 0};

const void* items1b5718_3[] = {&d1b566c, &d1b56a4, &d1b56e8};

ControlList controlList1b5724 = {3, items1b5718_3};

}  // namespace

extern "C" ControlDescription Enable1080IValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b5724, Size(sizeof(controlList1b5724)), nullptr, 0}};

namespace {

TextData textData1b58e4 = {0x110f, &font1a79dc};

ControlDescription d1b58ec = {{1, 0, 0, 40, 40, 230, 35, 0},
    &textData1b58e4, Size(sizeof(textData1b58e4)), nullptr, 0};

TextData textData1b591c = {0x110f, &font1a79b8};

ControlDescription d1b5924 = {{1, 2, 0, 285, 40, 115, 35, 0},
    &textData1b591c, Size(sizeof(textData1b591c)), nullptr, 0};

TextData textData1b575c = {0x1116, &font1a7b68};

ControlDescription d1b5764 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b575c, Size(sizeof(textData1b575c)), nullptr, 0};

FrameData frameData1b5794 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b57b0 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5794, Size(sizeof(frameData1b5794)), nullptr, 0};

const void* items1b57e0_2[] = {&d1b5764, &d1b57b0};

ControlList controlList1b57e8 = {2, items1b57e0_2};

ControlDescription d1b57f0 = {{0, 0x1116, 0, 0, 0, 300, 35, 0},
    &controlList1b57e8, Size(sizeof(controlList1b57e8)), nullptr, 0};

TextData textData1b5820 = {0x1117, &font1a7b68};

ControlDescription d1b5828 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b5820, Size(sizeof(textData1b5820)), nullptr, 0};

FrameData frameData1b5858 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5874 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5858, Size(sizeof(frameData1b5858)), nullptr, 0};

const void* items1b58a4_2[] = {&d1b5828, &d1b5874};

ControlList controlList1b58ac = {2, items1b58a4_2};

ControlDescription d1b58b4 = {{0, 0x1117, 0, 0, 0, 300, 35, 0},
    &controlList1b58ac, Size(sizeof(controlList1b58ac)), nullptr, 0};

const void* items1b5954_2[] = {&d1b57f0, &d1b58b4};

ListData listData1b595c = {{2, items1b5954_2}, &d1a8510};

ControlDescription d1b5968 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b595c, Size(sizeof(listData1b595c)), nullptr, 0};

const void* items1b5998_3[] = {&d1b58ec, &d1b5924, &d1b5968};

ControlList controlList1b59a4 = {3, items1b5998_3};

}  // namespace

extern "C" ControlDescription EnablePAL60Value_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b59a4, Size(sizeof(controlList1b59a4)), nullptr, 0}};

namespace {

TextData textData1b5c28 = {0x111d, &font1a79dc};

ControlDescription d1b5c30 = {{1, 0, 0, 0, 40, 205, 28, 0},
    &textData1b5c28, Size(sizeof(textData1b5c28)), nullptr, 0};

TextData textData1b5c60 = {0x111d, &font1a79b8};

ControlDescription d1b5c68 = {{1, 2, 0, 220, 40, 205, 35, 0},
    &textData1b5c60, Size(sizeof(textData1b5c60)), nullptr, 0};

TextData textData1b59dc = {0x111e, &font1a7b68};

ControlDescription d1b59e4 = {{1, 1, 0, 2, 5, 318, 30, 0},
    &textData1b59dc, Size(sizeof(textData1b59dc)), nullptr, 0};

FrameData frameData1b5a14 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5a30 = {{6, 3, 0, 0, 0, 320, 35, 0},
    &frameData1b5a14, Size(sizeof(frameData1b5a14)), nullptr, 0};

const void* items1b5a60_2[] = {&d1b59e4, &d1b5a30};

ControlList controlList1b5a68 = {2, items1b5a60_2};

ControlDescription d1b5a70 = {{0, 0x111e, 0, 0, 0, 320, 35, 0},
    &controlList1b5a68, Size(sizeof(controlList1b5a68)), nullptr, 0};

TextData textData1b5aa0 = {0x111f, &font1a7b68};

ControlDescription d1b5aa8 = {{1, 1, 0, 2, 5, 318, 30, 0},
    &textData1b5aa0, Size(sizeof(textData1b5aa0)), nullptr, 0};

FrameData frameData1b5ad8 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5af4 = {{6, 3, 0, 0, 0, 320, 35, 0},
    &frameData1b5ad8, Size(sizeof(frameData1b5ad8)), nullptr, 0};

const void* items1b5b24_2[] = {&d1b5aa8, &d1b5af4};

ControlList controlList1b5b2c = {2, items1b5b24_2};

ControlDescription d1b5b34 = {{0, 0x111f, 0, 0, 0, 320, 35, 0},
    &controlList1b5b2c, Size(sizeof(controlList1b5b2c)), nullptr, 0};

TextData textData1b5b64 = {0x1120, &font1a7b68};

ControlDescription d1b5b6c = {{1, 1, 0, 2, 5, 318, 30, 0},
    &textData1b5b64, Size(sizeof(textData1b5b64)), nullptr, 0};

FrameData frameData1b5b9c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5bb8 = {{6, 3, 0, 0, 0, 320, 35, 0},
    &frameData1b5b9c, Size(sizeof(frameData1b5b9c)), nullptr, 0};

const void* items1b5be8_2[] = {&d1b5b6c, &d1b5bb8};

ControlList controlList1b5bf0 = {2, items1b5be8_2};

ControlDescription d1b5bf8 = {{0, 0x1120, 0, 0, 0, 320, 35, 0},
    &controlList1b5bf0, Size(sizeof(controlList1b5bf0)), nullptr, 0};

const void* items1b5c98_3[] = {&d1b5a70, &d1b5b34, &d1b5bf8};

ListData listData1b5ca4 = {{3, items1b5c98_3}, &d1a8510};

ControlDescription d1b5cb0 = {{2, 1, 0, 65, 90, 350, 200, 0},
    &listData1b5ca4, Size(sizeof(listData1b5ca4)), nullptr, 0};

const void* items1b5ce0_3[] = {&d1b5c30, &d1b5c68, &d1b5cb0};

ControlList controlList1b5cec = {3, items1b5ce0_3};

}  // namespace

extern "C" ControlDescription SpeakersValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b5cec, Size(sizeof(controlList1b5cec)), nullptr, 0}};

namespace {

TextData textData1b5eac = {0x1121, &font1a79dc};

ControlDescription d1b5eb4 = {{1, 0, 0, 40, 40, 225, 35, 0},
    &textData1b5eac, Size(sizeof(textData1b5eac)), nullptr, 0};

TextData textData1b5ee4 = {0x1121, &font1a79b8};

ControlDescription d1b5eec = {{1, 2, 0, 275, 40, 115, 35, 0},
    &textData1b5ee4, Size(sizeof(textData1b5ee4)), nullptr, 0};

TextData textData1b5d24 = {0x1114, &font1a7b68};

ControlDescription d1b5d2c = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b5d24, Size(sizeof(textData1b5d24)), nullptr, 0};

FrameData frameData1b5d5c = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5d78 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5d5c, Size(sizeof(frameData1b5d5c)), nullptr, 0};

const void* items1b5da8_2[] = {&d1b5d2c, &d1b5d78};

ControlList controlList1b5db0 = {2, items1b5da8_2};

ControlDescription d1b5db8 = {{0, 0x1114, 0, 0, 0, 300, 35, 0},
    &controlList1b5db0, Size(sizeof(controlList1b5db0)), nullptr, 0};

TextData textData1b5de8 = {0x1115, &font1a7b68};

ControlDescription d1b5df0 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b5de8, Size(sizeof(textData1b5de8)), nullptr, 0};

FrameData frameData1b5e20 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5e3c = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5e20, Size(sizeof(frameData1b5e20)), nullptr, 0};

const void* items1b5e6c_2[] = {&d1b5df0, &d1b5e3c};

ControlList controlList1b5e74 = {2, items1b5e6c_2};

ControlDescription d1b5e7c = {{0, 0x1115, 0, 0, 0, 300, 35, 0},
    &controlList1b5e74, Size(sizeof(controlList1b5e74)), nullptr, 0};

const void* items1b5f1c_2[] = {&d1b5db8, &d1b5e7c};

ListData listData1b5f24 = {{2, items1b5f1c_2}, &d1a8510};

ControlDescription d1b5f30 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b5f24, Size(sizeof(listData1b5f24)), nullptr, 0};

const void* items1b5f60_3[] = {&d1b5eb4, &d1b5eec, &d1b5f30};

ControlList controlList1b5f6c = {3, items1b5f60_3};

}  // namespace

extern "C" ControlDescription EnableDolbyDigitalValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b5f6c, Size(sizeof(controlList1b5f6c)), nullptr, 0}};

namespace {

TextData textData1b612c = {0x1122, &font1a79dc};

ControlDescription d1b6134 = {{1, 0, 0, 40, 40, 105, 35, 0},
    &textData1b612c, Size(sizeof(textData1b612c)), nullptr, 0};

TextData textData1b6164 = {0x1122, &font1a79b8};

ControlDescription d1b616c = {{1, 2, 0, 160, 40, 115, 35, 0},
    &textData1b6164, Size(sizeof(textData1b6164)), nullptr, 0};

TextData textData1b5fa4 = {0x1114, &font1a7b68};

ControlDescription d1b5fac = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b5fa4, Size(sizeof(textData1b5fa4)), nullptr, 0};

FrameData frameData1b5fdc = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b5ff8 = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b5fdc, Size(sizeof(frameData1b5fdc)), nullptr, 0};

const void* items1b6028_2[] = {&d1b5fac, &d1b5ff8};

ControlList controlList1b6030 = {2, items1b6028_2};

ControlDescription d1b6038 = {{0, 0x1114, 0, 0, 0, 300, 35, 0},
    &controlList1b6030, Size(sizeof(controlList1b6030)), nullptr, 0};

TextData textData1b6068 = {0x1115, &font1a7b68};

ControlDescription d1b6070 = {{1, 1, 0, 2, 5, 298, 30, 0},
    &textData1b6068, Size(sizeof(textData1b6068)), nullptr, 0};

FrameData frameData1b60a0 = {colour::kOutline, 0, 2, 0, 0, 0, 0};

ControlDescription d1b60bc = {{6, 3, 0, 0, 0, 300, 35, 0},
    &frameData1b60a0, Size(sizeof(frameData1b60a0)), nullptr, 0};

const void* items1b60ec_2[] = {&d1b6070, &d1b60bc};

ControlList controlList1b60f4 = {2, items1b60ec_2};

ControlDescription d1b60fc = {{0, 0x1115, 0, 0, 0, 300, 35, 0},
    &controlList1b60f4, Size(sizeof(controlList1b60f4)), nullptr, 0};

const void* items1b619c_2[] = {&d1b6038, &d1b60fc};

ListData listData1b61a4 = {{2, items1b619c_2}, &d1a8510};

ControlDescription d1b61b0 = {{2, 1, 0, 40, 90, 100, 80, 0},
    &listData1b61a4, Size(sizeof(listData1b61a4)), nullptr, 0};

const void* items1b61e0_3[] = {&d1b6134, &d1b616c, &d1b61b0};

ControlList controlList1b61ec = {3, items1b61e0_3};

}  // namespace

extern "C" ControlDescription EnableDTSValue_description[1] = {
    {{0, 0, 0x6b, 75, 139, 429, 225, 0},
     &controlList1b61ec, Size(sizeof(controlList1b61ec)), nullptr, 0}};

namespace {

TextData textData1b6304 = {0x64, &font1a7928};

ControlDescription d1b630c = {{1, 1, 0, 0, 0, 429, 27, 0},
    &textData1b6304, Size(sizeof(textData1b6304)), nullptr, 0};

const void* items1b633c_1[] = {&d1b630c};

ControlList controlList1b6340 = {1, items1b633c_1};

TextData textData1b6378 = {0x6e, &font1a7928};

ControlDescription d1b6380 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6378, Size(sizeof(textData1b6378)), nullptr, 0};

const void* items1b63b0_1[] = {&d1b6380};

ControlList controlList1b63b4 = {1, items1b63b0_1};

TextData textData1b66d4 = {0x8c, &font1a7928};

ControlDescription d1b66dc = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b66d4, Size(sizeof(textData1b66d4)), nullptr, 0};

const void* items1b670c_1[] = {&d1b66dc};

ControlList controlList1b6710 = {1, items1b670c_1};

TextData textData1b6830 = {0x96, &font1a7928};

ControlDescription d1b6838 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6830, Size(sizeof(textData1b6830)), nullptr, 0};

const void* items1b6868_1[] = {&d1b6838};

ControlList controlList1b686c = {1, items1b6868_1};

TextData textData1b6224 = {0x4d, &font1a7970};

ControlDescription d1b622c = {{1, 0x64, 0, 2, 5, 190, 20, 0},
    &textData1b6224, Size(sizeof(textData1b6224)), nullptr, 0};

TextData textData1b625c = {0x4e, &font1a7994};

ControlDescription d1b6264 = {{1, 0x65, 0, 205, 5, 240, 20, 0},
    &textData1b625c, Size(sizeof(textData1b625c)), nullptr, 0};

const void* items1b7d64_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7d6c = {2, items1b7d64_2};

ValueItemData valueItem1b8a94 = {0x6c, 0xfd2, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x6c)};

ControlDescription d1b7d74 = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &controlList1b7d6c, Size(sizeof(controlList1b7d6c)), &valueItem1b8a94, sizeof(valueItem1b8a94)};

const void* items1b7da4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7dac = {2, items1b7da4_2};

ValueItemData valueItem1b8ab4 = {0x6d, 0xfd3, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x6d)};

ControlDescription d1b7db4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7dac, Size(sizeof(controlList1b7dac)), &valueItem1b8ab4, sizeof(valueItem1b8ab4)};

const void* items1b7de4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7dec = {2, items1b7de4_2};

ValueItemData valueItem1b8ad4 = {0x6e, 0xfd4, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x6e)};

ControlDescription d1b7df4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7dec, Size(sizeof(controlList1b7dec)), &valueItem1b8ad4, sizeof(valueItem1b8ad4)};

const void* items1b7e24_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7e2c = {2, items1b7e24_2};

ValueItemData valueItem1b8af4 = {0x6f, 0xfd5, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x6f)};

ControlDescription d1b7e34 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7e2c, Size(sizeof(controlList1b7e2c)), &valueItem1b8af4, sizeof(valueItem1b8af4)};

const void* items1b7e64_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7e6c = {2, items1b7e64_2};

ValueItemData valueItem1b8b14 = {0x79, 0xfd6, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x79)};

ControlDescription d1b7e74 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7e6c, Size(sizeof(controlList1b7e6c)), &valueItem1b8b14, sizeof(valueItem1b8b14)};

const void* items1b84d0_5[] = {&d1b7d74, &d1b7db4, &d1b7df4, &d1b7e34, &d1b7e74};

ListData listData1b84e4 = {{5, items1b84d0_5}, &d1a84c4};

ControlDescription d1b84f0 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b84e4, Size(sizeof(listData1b84e4)), nullptr, 0};

SubMenuData subMenu1b8734 = {0, &d1b84f0, 0x97, 0x3aca};

ControlDescription d1b6874 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b686c, Size(sizeof(controlList1b686c)), &subMenu1b8734, sizeof(subMenu1b8734)};

TextData textData1b68a4 = {0x98, &font1a7928};

ControlDescription d1b68ac = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b68a4, Size(sizeof(textData1b68a4)), nullptr, 0};

const void* items1b68dc_1[] = {&d1b68ac};

ControlList controlList1b68e0 = {1, items1b68dc_1};

const void* items1b7ea4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7eac = {2, items1b7ea4_2};

ValueItemData valueItem1b8b34 = {0x70, 0xfdc, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x70)};

ControlDescription d1b7eb4 = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &controlList1b7eac, Size(sizeof(controlList1b7eac)), &valueItem1b8b34, sizeof(valueItem1b8b34)};

const void* items1b7ee4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7eec = {2, items1b7ee4_2};

ValueItemData valueItem1b8b54 = {0x71, 0xfdd, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x71)};

ControlDescription d1b7ef4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7eec, Size(sizeof(controlList1b7eec)), &valueItem1b8b54, sizeof(valueItem1b8b54)};

const void* items1b7f24_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7f2c = {2, items1b7f24_2};

ValueItemData valueItem1b8b74 = {0x72, 0xfde, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x72)};

ControlDescription d1b7f34 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7f2c, Size(sizeof(controlList1b7f2c)), &valueItem1b8b74, sizeof(valueItem1b8b74)};

const void* items1b8520_3[] = {&d1b7eb4, &d1b7ef4, &d1b7f34};

ListData listData1b852c = {{3, items1b8520_3}, &d1a84c4};

ControlDescription d1b8538 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b852c, Size(sizeof(listData1b852c)), nullptr, 0};

SubMenuData subMenu1b8744 = {0, &d1b8538, 0x99, 0x3acb};

ControlDescription d1b68e8 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b68e0, Size(sizeof(controlList1b68e0)), &subMenu1b8744, sizeof(subMenu1b8744)};

TextData textData1b6918 = {0x9a, &font1a7928};

ControlDescription d1b6920 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6918, Size(sizeof(textData1b6918)), nullptr, 0};

const void* items1b6950_1[] = {&d1b6920};

ControlList controlList1b6954 = {1, items1b6950_1};

const void* items1b7f64_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7f6c = {2, items1b7f64_2};

ValueItemData valueItem1b8b94 = {0x73, 0xfe6, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x73)};

ControlDescription d1b7f74 = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &controlList1b7f6c, Size(sizeof(controlList1b7f6c)), &valueItem1b8b94, sizeof(valueItem1b8b94)};

const void* items1b7fa4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7fac = {2, items1b7fa4_2};

ValueItemData valueItem1b8bb4 = {0x74, 0xfe7, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x74)};

ControlDescription d1b7fb4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7fac, Size(sizeof(controlList1b7fac)), &valueItem1b8bb4, sizeof(valueItem1b8bb4)};

const void* items1b7fe4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7fec = {2, items1b7fe4_2};

ValueItemData valueItem1b8bd4 = {0x75, 0xfe8, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x75)};

ControlDescription d1b7ff4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7fec, Size(sizeof(controlList1b7fec)), &valueItem1b8bd4, sizeof(valueItem1b8bd4)};

const void* items1b8024_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b802c = {2, items1b8024_2};

ValueItemData valueItem1b8bf4 = {0x76, 0xfe9, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x76)};

ControlDescription d1b8034 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b802c, Size(sizeof(controlList1b802c)), &valueItem1b8bf4, sizeof(valueItem1b8bf4)};

const void* items1b8568_4[] = {&d1b7f74, &d1b7fb4, &d1b7ff4, &d1b8034};

ListData listData1b8578 = {{4, items1b8568_4}, &d1a84c4};

ControlDescription d1b8584 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8578, Size(sizeof(listData1b8578)), nullptr, 0};

SubMenuData subMenu1b8754 = {0, &d1b8584, 0x9b, 0x3acc};

ControlDescription d1b695c = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6954, Size(sizeof(controlList1b6954)), &subMenu1b8754, sizeof(subMenu1b8754)};

TextData textData1b698c = {0x9c, &font1a7928};

ControlDescription d1b6994 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b698c, Size(sizeof(textData1b698c)), nullptr, 0};

const void* items1b69c4_1[] = {&d1b6994};

ControlList controlList1b69c8 = {1, items1b69c4_1};

const void* items1b8064_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b806c = {2, items1b8064_2};

ValueItemData valueItem1b8c14 = {0x77, 0xff0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x77)};

ControlDescription d1b8074 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b806c, Size(sizeof(controlList1b806c)), &valueItem1b8c14, sizeof(valueItem1b8c14)};

const void* items1b80a4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b80ac = {2, items1b80a4_2};

ValueItemData valueItem1b8c34 = {0x78, 0xff1, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x78)};

ControlDescription d1b80b4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b80ac, Size(sizeof(controlList1b80ac)), &valueItem1b8c34, sizeof(valueItem1b8c34)};

const void* items1b85b4_2[] = {&d1b8074, &d1b80b4};

ListData listData1b85bc = {{2, items1b85b4_2}, &d1a84c4};

ControlDescription d1b85c8 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b85bc, Size(sizeof(listData1b85bc)), nullptr, 0};

SubMenuData subMenu1b8764 = {0, &d1b85c8, 0x9d, 0x3acd};

ControlDescription d1b69d0 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b69c8, Size(sizeof(controlList1b69c8)), &subMenu1b8764, sizeof(subMenu1b8764)};

const void* items1b8484_4[] = {&d1b6874, &d1b68e8, &d1b695c, &d1b69d0};

ListData listData1b8494 = {{4, items1b8484_4}, &d1a84c4};

ControlDescription d1b84a0 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8494, Size(sizeof(listData1b8494)), nullptr, 0};

SubMenuData subMenu1b8714 = {0, &d1b84a0, 0x8d, 0x36bf};

ControlDescription d1b6718 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6710, Size(sizeof(controlList1b6710)), &subMenu1b8714, sizeof(subMenu1b8714)};

TextData textData1b6748 = {0x8e, &font1a7928};

ControlDescription d1b6750 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6748, Size(sizeof(textData1b6748)), nullptr, 0};

const void* items1b6780_1[] = {&d1b6750};

ControlList controlList1b6784 = {1, items1b6780_1};

const void* items1b7be4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7bec = {2, items1b7be4_2};

ValueItemData valueItem1b89d4 = {0x65, 0xfa1, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x65)};

ControlDescription d1b7bf4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7bec, Size(sizeof(controlList1b7bec)), &valueItem1b89d4, sizeof(valueItem1b89d4)};

const void* items1b7c24_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7c2c = {2, items1b7c24_2};

ValueItemData valueItem1b89f4 = {0x66, 0xfd2, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x66)};

ControlDescription d1b7c34 = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &controlList1b7c2c, Size(sizeof(controlList1b7c2c)), &valueItem1b89f4, sizeof(valueItem1b89f4)};

const void* items1b7c64_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7c6c = {2, items1b7c64_2};

ValueItemData valueItem1b8a14 = {0x67, 0xfa3, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x67)};

ControlDescription d1b7c74 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7c6c, Size(sizeof(controlList1b7c6c)), &valueItem1b8a14, sizeof(valueItem1b8a14)};

const void* items1b7ca4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7cac = {2, items1b7ca4_2};

ValueItemData valueItem1b8a34 = {0x68, 0xfa4, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x68)};

ControlDescription d1b7cb4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7cac, Size(sizeof(controlList1b7cac)), &valueItem1b8a34, sizeof(valueItem1b8a34)};

const void* items1b7ce4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7cec = {2, items1b7ce4_2};

ValueItemData valueItem1b8a54 = {0x69, 0xfa5, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x69)};

ControlDescription d1b7cf4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7cec, Size(sizeof(controlList1b7cec)), &valueItem1b8a54, sizeof(valueItem1b8a54)};

const void* items1b7d24_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b7d2c = {2, items1b7d24_2};

ValueItemData valueItem1b8a74 = {0x6a, 0xfa6, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x6a)};

ControlDescription d1b7d34 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b7d2c, Size(sizeof(controlList1b7d2c)), &valueItem1b8a74, sizeof(valueItem1b8a74)};

const void* items1b8430_6[] = {&d1b7bf4, &d1b7c34, &d1b7c74, &d1b7cb4, &d1b7cf4, &d1b7d34};

ListData listData1b8448 = {{6, items1b8430_6}, &d1a84c4};

ControlDescription d1b8454 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8448, Size(sizeof(listData1b8448)), nullptr, 0};

SubMenuData subMenu1b8724 = {0, &d1b8454, 0x8f, 0x36c0};

ControlDescription d1b678c = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6784, Size(sizeof(controlList1b6784)), &subMenu1b8724, sizeof(subMenu1b8724)};

TextData textData1b67bc = {3, &font1a7928};

ControlDescription d1b67c4 = {{1, 0x3e8, 0, 3, 2, 426, 25, 0},
    &textData1b67bc, Size(sizeof(textData1b67bc)), nullptr, 0};

const void* items1b67f4_1[] = {&d1b67c4};

ControlList controlList1b67f8 = {1, items1b67f4_1};

ControlDescription d1b6800 = {{0, 0, 0x73, 0, 0, 429, 27, 0},
    &controlList1b67f8, Size(sizeof(controlList1b67f8)), nullptr, 0};

// "FTP User" and "FTP Password": XShell's own additions (ftp_account.cpp). Their
// names start where the screen's other entries do, not in the two settings columns,
// and each value follows its name.
TextData ftpNameText = {0x4d, &font1a7928};

ControlDescription ftpName = {{1, 0x64, 0, 3, 2, 150, 25, 0},
    &ftpNameText, Size(sizeof(ftpNameText)), nullptr, 0};

TextData ftpValueText = {0x4e, &font1a7928};

ControlDescription ftpUserValue = {{1, 0x65, 0, 105, 2, 320, 25, 0},
    &ftpValueText, Size(sizeof(ftpValueText)), nullptr, 0};

ControlDescription ftpPasswordValue = {{1, 0x65, 0, 153, 2, 272, 25, 0},
    &ftpValueText, Size(sizeof(ftpValueText)), nullptr, 0};

const void* ftpUserParts[] = {&ftpName, &ftpUserValue};

ControlList ftpUserList = {2, ftpUserParts};

const void* ftpPasswordParts[] = {&ftpName, &ftpPasswordValue};

ControlList ftpPasswordList = {2, ftpPasswordParts};

ValueItemData ftpUserItem = {0xf1, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf1)};

ControlDescription ftpUserEntry = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &ftpUserList, Size(sizeof(ftpUserList)), &ftpUserItem, sizeof(ftpUserItem)};

ValueItemData ftpPasswordItem = {0xf2, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf2)};

ControlDescription ftpPasswordEntry = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &ftpPasswordList, Size(sizeof(ftpPasswordList)), &ftpPasswordItem, sizeof(ftpPasswordItem)};

const void* items1b823c_3[] = {&d1b6718, &d1b678c, &ftpUserEntry, &ftpPasswordEntry, &d1b6800};

ListData listData1b8248 = {{5, items1b823c_3}, &d1a84c4};

ControlDescription d1b8254 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8248, Size(sizeof(listData1b8248)), nullptr, 0};

SubMenuData subMenu1b86d4 = {0, &d1b8254, 0x6e, 0x36b0};

ControlDescription d1b63bc = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b63b4, Size(sizeof(controlList1b63b4)), &subMenu1b86d4, sizeof(subMenu1b86d4)};

TextData textData1b63ec = {0x70, &font1a7928};

ControlDescription d1b63f4 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b63ec, Size(sizeof(textData1b63ec)), nullptr, 0};

const void* items1b6424_1[] = {&d1b63f4};

ControlList controlList1b6428 = {1, items1b6424_1};

const void* items1b6a00_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6a08 = {2, items1b6a00_2};

ValueItemData valueItem1b8774 = {0x82, 0xbe, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x82)};

ControlDescription d1b6a10 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6a08, Size(sizeof(controlList1b6a08)), &valueItem1b8774, sizeof(valueItem1b8774)};

const void* items1b6a40_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6a48 = {2, items1b6a40_2};

ValueItemData valueItem1b8794 = {0x83, 0xbf, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x83)};

ControlDescription d1b6a50 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6a48, Size(sizeof(controlList1b6a48)), &valueItem1b8794, sizeof(valueItem1b8794)};

const void* items1b6a80_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6a88 = {2, items1b6a80_2};

ValueItemData valueItem1b87b4 = {0x84, 0x1004, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x84)};

ControlDescription d1b6a90 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6a88, Size(sizeof(controlList1b6a88)), &valueItem1b87b4, sizeof(valueItem1b87b4)};

const void* items1b6ac0_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6ac8 = {2, items1b6ac0_2};

ValueItemData valueItem1b87d4 = {0x85, 0x1036, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x85)};

ControlDescription d1b6ad0 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6ac8, Size(sizeof(controlList1b6ac8)), &valueItem1b87d4, sizeof(valueItem1b87d4)};

const void* items1b6b00_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6b08 = {2, items1b6b00_2};

ValueItemData valueItem1b87f4 = {0x86, 0xc0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x86)};

ControlDescription d1b6b10 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6b08, Size(sizeof(controlList1b6b08)), &valueItem1b87f4, sizeof(valueItem1b87f4)};

const void* items1b6b40_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6b48 = {2, items1b6b40_2};

ValueItemData valueItem1b8814 = {0x87, 0xc1, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x87)};

ControlDescription d1b6b50 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6b48, Size(sizeof(controlList1b6b48)), &valueItem1b8814, sizeof(valueItem1b8814)};

const void* items1b6b80_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6b88 = {2, items1b6b80_2};

ValueItemData valueItem1b8834 = {0x88, 0x1091, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x88)};

ControlDescription d1b6b90 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6b88, Size(sizeof(controlList1b6b88)), &valueItem1b8834, sizeof(valueItem1b8834)};

const void* items1b6bc0_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6bc8 = {2, items1b6bc0_2};

ValueItemData valueItem1b8854 = {0x89, 0xc2, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x89)};

ControlDescription d1b6bd0 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6bc8, Size(sizeof(controlList1b6bc8)), &valueItem1b8854, sizeof(valueItem1b8854)};

const void* items1b6c00_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b6c08 = {2, items1b6c00_2};

ValueItemData valueItem1b8874 = {0x8a, 0xc3, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x8a)};

ControlDescription d1b6c10 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6c08, Size(sizeof(controlList1b6c08)), &valueItem1b8874, sizeof(valueItem1b8874)};

TextData textData1b6c40 = {0x1109, &font1a7a48};

ControlDescription d1b6c48 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6c40, Size(sizeof(textData1b6c40)), nullptr, 0};

const void* items1b6c78_1[] = {&d1b6c48};

ControlList controlList1b6c7c = {1, items1b6c78_1};

TextData textData1b6294 = {0x4d, &font1a7970};

ControlDescription d1b629c = {{1, 0x64, 0, 2, 5, 230, 20, 0},
    &textData1b6294, Size(sizeof(textData1b6294)), nullptr, 0};

TextData textData1b62cc = {0x4e, &font1a7994};

ControlDescription d1b62d4 = {{1, 0x65, 0, 240, 5, 200, 20, 0},
    &textData1b62cc, Size(sizeof(textData1b62cc)), nullptr, 0};

const void* items1b6cb4_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6cbc = {2, items1b6cb4_2};

ValueItemData valueItem1b88a4 = {0x96, 0x110b, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x96)};

ControlDescription d1b6cc4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6cbc, Size(sizeof(controlList1b6cbc)), &valueItem1b88a4, sizeof(valueItem1b88a4)};

const void* items1b6cf4_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6cfc = {2, items1b6cf4_2};

ValueItemData valueItem1b88c4 = {0x97, 0x110c, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x97)};

ControlDescription d1b6d04 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6cfc, Size(sizeof(controlList1b6cfc)), &valueItem1b88c4, sizeof(valueItem1b88c4)};

const void* items1b6d34_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6d3c = {2, items1b6d34_2};

ValueItemData valueItem1b88e4 = {0x98, 0x110d, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x98)};

ControlDescription d1b6d44 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6d3c, Size(sizeof(controlList1b6d3c)), &valueItem1b88e4, sizeof(valueItem1b88e4)};

const void* items1b6d74_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6d7c = {2, items1b6d74_2};

ValueItemData valueItem1b8904 = {0x99, 0x110e, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x99)};

ControlDescription d1b6d84 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6d7c, Size(sizeof(controlList1b6d7c)), &valueItem1b8904, sizeof(valueItem1b8904)};

const void* items1b6db4_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6dbc = {2, items1b6db4_2};

ValueItemData valueItem1b8924 = {0x9a, 0x110f, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x9a)};

ControlDescription d1b6dc4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6dbc, Size(sizeof(controlList1b6dbc)), &valueItem1b8924, sizeof(valueItem1b8924)};

const void* items1b6df4_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6dfc = {2, items1b6df4_2};

ValueItemData valueItem1b8944 = {0x8c, 0x111c, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x8c)};

ControlDescription d1b6e04 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6dfc, Size(sizeof(controlList1b6dfc)), &valueItem1b8944, sizeof(valueItem1b8944)};

const void* items1b6e34_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6e3c = {2, items1b6e34_2};

ValueItemData valueItem1b8964 = {0x8d, 0x1121, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x8d)};

ControlDescription d1b6e44 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6e3c, Size(sizeof(controlList1b6e3c)), &valueItem1b8964, sizeof(valueItem1b8964)};

const void* items1b6e74_2[] = {&d1b629c, &d1b62d4};

ControlList controlList1b6e7c = {2, items1b6e74_2};

ValueItemData valueItem1b8984 = {0x8e, 0x1122, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x8e)};

ControlDescription d1b6e84 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6e7c, Size(sizeof(controlList1b6e7c)), &valueItem1b8984, sizeof(valueItem1b8984)};

const void* items1b82e8_8[] = {&d1b6cc4, &d1b6d04, &d1b6d44, &d1b6d84, &d1b6dc4, &d1b6e04, &d1b6e44, &d1b6e84};

ListData listData1b8308 = {{8, items1b82e8_8}, &d1a84c4};

ControlDescription d1b8314 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8308, Size(sizeof(listData1b8308)), nullptr, 0};

SubMenuData subMenu1b8894 = {0, &d1b8314, 0xc4, 0x110a};

ControlDescription d1b6c84 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6c7c, Size(sizeof(controlList1b6c7c)), &subMenu1b8894, sizeof(subMenu1b8894)};

// "Synchronise Clock", after the clock: XShell's own addition (clock_setting.cpp).
ValueItemData syncClockItem = {0xf0, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf0)};

ControlList syncClockList = {2, items1b6b00_2};

ControlDescription syncClockEntry = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &syncClockList, Size(sizeof(syncClockList)), &syncClockItem, sizeof(syncClockItem)};

// "Theme Music", after the theme: XShell's own addition (music.cpp).
ValueItemData musicItem = {0xf4, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf4)};

ControlDescription musicEntry = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &syncClockList, Size(sizeof(syncClockList)), &musicItem, sizeof(musicItem)};

// "Screensaver", after the music: XShell's own addition (screensaver.cpp).
ValueItemData screensaverItem = {0xf9, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf9)};

ControlDescription screensaverEntry = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &syncClockList, Size(sizeof(syncClockList)), &screensaverItem, sizeof(screensaverItem)};

// "Programs Folder": XShell's own addition (programs_drive.cpp).
ValueItemData programsItem = {0xf5, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf5)};

ControlDescription programsEntry = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6b48, Size(sizeof(controlList1b6b48)), &programsItem, sizeof(programsItem)};

// "Theme", after XShell's language: XShell's own addition (theme.cpp).
ValueItemData themeItem = {0xf3, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf3)};

ControlDescription themeEntry = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b6b48, Size(sizeof(controlList1b6b48)), &themeItem, sizeof(themeItem)};

const void* items1b8284_10[] = {&d1b6a10, &d1b6a50, &d1b6a90, &d1b6ad0, &d1b6b10, &syncClockEntry, &d1b6b50, &themeEntry, &musicEntry, &screensaverEntry, &programsEntry, &d1b6b90, &d1b6bd0, &d1b6c10, &d1b6c84};

ListData listData1b82ac = {{15, items1b8284_10}, &d1a84c4};

ControlDescription d1b82b8 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b82ac, Size(sizeof(listData1b82ac)), nullptr, 0};

SubMenuData subMenu1b86e4 = {0, &d1b82b8, 0x70, 0x36b1};

ControlDescription d1b6430 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6428, Size(sizeof(controlList1b6428)), &subMenu1b86e4, sizeof(subMenu1b86e4)};

TextData textData1b6460 = {0x71, &font1a7928};

ControlDescription d1b6468 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6460, Size(sizeof(textData1b6460)), nullptr, 0};

const void* items1b6498_1[] = {&d1b6468};

ControlList controlList1b649c = {1, items1b6498_1};

FontDescription font1a794c = {0xe, 1, 0x4e23, colour::kText, 0, 1, 1, 0, 0};

TextData textData1b6eb4 = {0xfa, &font1a794c};

ControlDescription d1b6ebc = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6eb4, Size(sizeof(textData1b6eb4)), nullptr, 0};

const void* items1b6eec_1[] = {&d1b6ebc};

ControlList controlList1b6ef0 = {1, items1b6eec_1};

ControlDescription d1b6ef8 = {{0, 0xfa, 0, 0, 0, 429, 27, 0},
    &controlList1b6ef0, Size(sizeof(controlList1b6ef0)), nullptr, 0};

TextData textData1b6f28 = {0xfd, &font1a794c};

ControlDescription d1b6f30 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6f28, Size(sizeof(textData1b6f28)), nullptr, 0};

const void* items1b6f60_1[] = {&d1b6f30};

ControlList controlList1b6f64 = {1, items1b6f60_1};

ControlDescription d1b6f6c = {{0, 0xfd, 0, 0, 0, 429, 27, 0},
    &controlList1b6f64, Size(sizeof(controlList1b6f64)), nullptr, 0};

TextData textData1b75f4 = {0x130, &font1a794c};

ControlDescription d1b75fc = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b75f4, Size(sizeof(textData1b75f4)), nullptr, 0};

const void* items1b762c_1[] = {&d1b75fc};

ControlList controlList1b7630 = {1, items1b762c_1};

ControlDescription d1b7638 = {{0, 0x130, 0, 0, 0, 429, 27, 0},
    &controlList1b7630, Size(sizeof(controlList1b7630)), nullptr, 0};

TextData textData1b6f9c = {0x103, &font1a794c};

ControlDescription d1b6fa4 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6f9c, Size(sizeof(textData1b6f9c)), nullptr, 0};

const void* items1b6fd4_1[] = {&d1b6fa4};

ControlList controlList1b6fd8 = {1, items1b6fd4_1};

ControlDescription d1b6fe0 = {{0, 0x103, 0, 0, 0, 429, 27, 0},
    &controlList1b6fd8, Size(sizeof(controlList1b6fd8)), nullptr, 0};

TextData textData1b7010 = {0x106, &font1a794c};

ControlDescription d1b7018 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7010, Size(sizeof(textData1b7010)), nullptr, 0};

const void* items1b7048_1[] = {&d1b7018};

ControlList controlList1b704c = {1, items1b7048_1};

ControlDescription d1b7054 = {{0, 0x106, 0, 0, 0, 429, 27, 0},
    &controlList1b704c, Size(sizeof(controlList1b704c)), nullptr, 0};

TextData textData1b7084 = {0x109, &font1a794c};

ControlDescription d1b708c = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7084, Size(sizeof(textData1b7084)), nullptr, 0};

const void* items1b70bc_1[] = {&d1b708c};

ControlList controlList1b70c0 = {1, items1b70bc_1};

ControlDescription d1b70c8 = {{0, 0x109, 0, 0, 0, 429, 27, 0},
    &controlList1b70c0, Size(sizeof(controlList1b70c0)), nullptr, 0};

TextData textData1b70f8 = {0x10c, &font1a794c};

ControlDescription d1b7100 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b70f8, Size(sizeof(textData1b70f8)), nullptr, 0};

const void* items1b7130_1[] = {&d1b7100};

ControlList controlList1b7134 = {1, items1b7130_1};

ControlDescription d1b713c = {{0, 0x10c, 0, 0, 0, 429, 27, 0},
    &controlList1b7134, Size(sizeof(controlList1b7134)), nullptr, 0};

TextData textData1b716c = {0x10f, &font1a794c};

ControlDescription d1b7174 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b716c, Size(sizeof(textData1b716c)), nullptr, 0};

const void* items1b71a4_1[] = {&d1b7174};

ControlList controlList1b71a8 = {1, items1b71a4_1};

ControlDescription d1b71b0 = {{0, 0x10f, 0, 0, 0, 429, 27, 0},
    &controlList1b71a8, Size(sizeof(controlList1b71a8)), nullptr, 0};

TextData textData1b71e0 = {0x112, &font1a794c};

ControlDescription d1b71e8 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b71e0, Size(sizeof(textData1b71e0)), nullptr, 0};

const void* items1b7218_1[] = {&d1b71e8};

ControlList controlList1b721c = {1, items1b7218_1};

ControlDescription d1b7224 = {{0, 0x112, 0, 0, 0, 429, 27, 0},
    &controlList1b721c, Size(sizeof(controlList1b721c)), nullptr, 0};

TextData textData1b7254 = {0x115, &font1a794c};

ControlDescription d1b725c = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7254, Size(sizeof(textData1b7254)), nullptr, 0};

const void* items1b728c_1[] = {&d1b725c};

ControlList controlList1b7290 = {1, items1b728c_1};

ControlDescription d1b7298 = {{0, 0x115, 0, 0, 0, 429, 27, 0},
    &controlList1b7290, Size(sizeof(controlList1b7290)), nullptr, 0};

TextData textData1b72c8 = {0x118, &font1a794c};

ControlDescription d1b72d0 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b72c8, Size(sizeof(textData1b72c8)), nullptr, 0};

const void* items1b7300_1[] = {&d1b72d0};

ControlList controlList1b7304 = {1, items1b7300_1};

ControlDescription d1b730c = {{0, 0x118, 0, 0, 0, 429, 27, 0},
    &controlList1b7304, Size(sizeof(controlList1b7304)), nullptr, 0};

TextData textData1b733c = {0x11b, &font1a794c};

ControlDescription d1b7344 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b733c, Size(sizeof(textData1b733c)), nullptr, 0};

const void* items1b7374_1[] = {&d1b7344};

ControlList controlList1b7378 = {1, items1b7374_1};

ControlDescription d1b7380 = {{0, 0x11b, 0, 0, 0, 429, 27, 0},
    &controlList1b7378, Size(sizeof(controlList1b7378)), nullptr, 0};

TextData textData1b73b0 = {0x11e, &font1a794c};

ControlDescription d1b73b8 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b73b0, Size(sizeof(textData1b73b0)), nullptr, 0};

const void* items1b73e8_1[] = {&d1b73b8};

ControlList controlList1b73ec = {1, items1b73e8_1};

ControlDescription d1b73f4 = {{0, 0x11e, 0, 0, 0, 429, 27, 0},
    &controlList1b73ec, Size(sizeof(controlList1b73ec)), nullptr, 0};

TextData textData1b7424 = {0x121, &font1a794c};

ControlDescription d1b742c = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7424, Size(sizeof(textData1b7424)), nullptr, 0};

const void* items1b745c_1[] = {&d1b742c};

ControlList controlList1b7460 = {1, items1b745c_1};

ControlDescription d1b7468 = {{0, 0x121, 0, 0, 0, 429, 27, 0},
    &controlList1b7460, Size(sizeof(controlList1b7460)), nullptr, 0};

TextData textData1b7498 = {0x12a, &font1a794c};

ControlDescription d1b74a0 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7498, Size(sizeof(textData1b7498)), nullptr, 0};

const void* items1b74d0_1[] = {&d1b74a0};

ControlList controlList1b74d4 = {1, items1b74d0_1};

ControlDescription d1b74dc = {{0, 0x12a, 0, 0, 0, 429, 27, 0},
    &controlList1b74d4, Size(sizeof(controlList1b74d4)), nullptr, 0};

TextData textData1b750c = {0x12d, &font1a794c};

ControlDescription d1b7514 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b750c, Size(sizeof(textData1b750c)), nullptr, 0};

const void* items1b7544_1[] = {&d1b7514};

ControlList controlList1b7548 = {1, items1b7544_1};

ControlDescription d1b7550 = {{0, 0x12d, 0, 0, 0, 429, 27, 0},
    &controlList1b7548, Size(sizeof(controlList1b7548)), nullptr, 0};

TextData textData1b7668 = {0x133, &font1a794c};

ControlDescription d1b7670 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7668, Size(sizeof(textData1b7668)), nullptr, 0};

const void* items1b76a0_1[] = {&d1b7670};

ControlList controlList1b76a4 = {1, items1b76a0_1};

ControlDescription d1b76ac = {{0, 0x133, 0, 0, 0, 429, 27, 0},
    &controlList1b76a4, Size(sizeof(controlList1b76a4)), nullptr, 0};

TextData textData1b76dc = {0x136, &font1a794c};

ControlDescription d1b76e4 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b76dc, Size(sizeof(textData1b76dc)), nullptr, 0};

const void* items1b7714_1[] = {&d1b76e4};

ControlList controlList1b7718 = {1, items1b7714_1};

ControlDescription d1b7720 = {{0, 0x136, 0, 0, 0, 429, 27, 0},
    &controlList1b7718, Size(sizeof(controlList1b7718)), nullptr, 0};

TextData textData1b7750 = {0x139, &font1a794c};

ControlDescription d1b7758 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7750, Size(sizeof(textData1b7750)), nullptr, 0};

const void* items1b7788_1[] = {&d1b7758};

ControlList controlList1b778c = {1, items1b7788_1};

ControlDescription d1b7794 = {{0, 0x139, 0, 0, 0, 429, 27, 0},
    &controlList1b778c, Size(sizeof(controlList1b778c)), nullptr, 0};

TextData textData1b7580 = {0x13c, &font1a794c};

ControlDescription d1b7588 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7580, Size(sizeof(textData1b7580)), nullptr, 0};

const void* items1b75b8_1[] = {&d1b7588};

ControlList controlList1b75bc = {1, items1b75b8_1};

ControlDescription d1b75c4 = {{0, 0x13c, 0, 0, 0, 429, 27, 0},
    &controlList1b75bc, Size(sizeof(controlList1b75bc)), nullptr, 0};

TextData textData1b77c4 = {0x100, &font1a794c};

ControlDescription d1b77cc = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b77c4, Size(sizeof(textData1b77c4)), nullptr, 0};

const void* items1b77fc_1[] = {&d1b77cc};

ControlList controlList1b7800 = {1, items1b77fc_1};

const void* items1b80e4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b80ec = {2, items1b80e4_2};

ValueItemData valueItem1b8c54 = {0xa0, 0x1777, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xa0)};

ControlDescription d1b80f4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b80ec, Size(sizeof(controlList1b80ec)), &valueItem1b8c54, sizeof(valueItem1b8c54)};

const void* items1b8124_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b812c = {2, items1b8124_2};

ValueItemData valueItem1b8c74 = {0xa1, 0x1779, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xa1)};

ControlDescription d1b8134 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b812c, Size(sizeof(controlList1b812c)), &valueItem1b8c74, sizeof(valueItem1b8c74)};

const void* items1b8164_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b816c = {2, items1b8164_2};

ValueItemData valueItem1b8c94 = {0xa2, 0x177b, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xa2)};

ControlDescription d1b8174 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b816c, Size(sizeof(controlList1b816c)), &valueItem1b8c94, sizeof(valueItem1b8c94)};

const void* items1b81a4_2[] = {&d1b622c, &d1b6264};

ControlList controlList1b81ac = {2, items1b81a4_2};

ValueItemData valueItem1b8cb4 = {0xa3, 0x177d, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xa3)};

ControlDescription d1b81b4 = {{0, 2, 0x67, 0, 0, 450, 27, 0},
    &controlList1b81ac, Size(sizeof(controlList1b81ac)), &valueItem1b8cb4, sizeof(valueItem1b8cb4)};

const void* items1b8678_4[] = {&d1b80f4, &d1b8134, &d1b8174, &d1b81b4};

ListData listData1b8688 = {{4, items1b8678_4}, &d1a84c4};

ControlDescription d1b8694 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8688, Size(sizeof(listData1b8688)), nullptr, 0};

SubMenuData subMenu1b89a4 = {0, &d1b8694, 0x101, 0x102};

ControlDescription d1b7808 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b7800, Size(sizeof(controlList1b7800)), &subMenu1b89a4, sizeof(subMenu1b89a4)};

TextData textData1b7838 = {0x124, &font1a794c};

ControlDescription d1b7840 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7838, Size(sizeof(textData1b7838)), nullptr, 0};

const void* items1b7870_1[] = {&d1b7840};

ControlList controlList1b7874 = {1, items1b7870_1};

const void* items1b85f8_1[] = {&d1b6a50};

ListData listData1b85fc = {{1, items1b85f8_1}, &d1a84c4};

ControlDescription d1b8608 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b85fc, Size(sizeof(listData1b85fc)), nullptr, 0};

SubMenuData subMenu1b89b4 = {0, &d1b8608, 0x125, 0x126};

ControlDescription d1b787c = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b7874, Size(sizeof(controlList1b7874)), &subMenu1b89b4, sizeof(subMenu1b89b4)};

TextData textData1b78ac = {0x127, &font1a794c};

ControlDescription d1b78b4 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b78ac, Size(sizeof(textData1b78ac)), nullptr, 0};

const void* items1b78e4_1[] = {&d1b78b4};

ControlList controlList1b78e8 = {1, items1b78e4_1};

const void* items1b8638_1[] = {&d1b6b10};

ListData listData1b863c = {{1, items1b8638_1}, &d1a84c4};

ControlDescription d1b8648 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b863c, Size(sizeof(listData1b863c)), nullptr, 0};

SubMenuData subMenu1b89c4 = {0, &d1b8648, 0x128, 0x129};

ControlDescription d1b78f0 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b78e8, Size(sizeof(controlList1b78e8)), &subMenu1b89c4, sizeof(subMenu1b89c4)};

const void* items1b8348_23[] = {&d1b6ef8, &d1b6f6c, &d1b7638, &d1b6fe0, &d1b7054, &d1b70c8, &d1b713c, &d1b71b0, &d1b7224, &d1b7298, &d1b730c, &d1b7380, &d1b73f4, &d1b7468, &d1b74dc, &d1b7550, &d1b76ac, &d1b7720, &d1b7794, &d1b75c4, &d1b7808, &d1b787c, &d1b78f0};

ListData listData1b83a4 = {{23, items1b8348_23}, &d1a84c4};

ControlDescription d1b83b0 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b83a4, Size(sizeof(listData1b83a4)), nullptr, 0};

SubMenuData subMenu1b86f4 = {0xc, &d1b83b0, 0x71, 0x36b2};

ControlDescription d1b64a4 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b649c, Size(sizeof(controlList1b649c)), &subMenu1b86f4, sizeof(subMenu1b86f4)};

TextData textData1b64d4 = {0x72, &font1a7928};

ControlDescription d1b64dc = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b64d4, Size(sizeof(textData1b64d4)), nullptr, 0};

const void* items1b650c_1[] = {&d1b64dc};

ControlList controlList1b6510 = {1, items1b650c_1};

TextData textData1b7920 = {0x14a, &font1a7928};

ControlDescription d1b7928 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7920, Size(sizeof(textData1b7920)), nullptr, 0};

const void* items1b7968_1[] = {&d1b7928};

ControlList controlList1b796c = {1, items1b7968_1};

SubMenuData subMenu1b7958 = {2, Number(0), 0x14a, 0x38a4};

ControlDescription d1b7974 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b796c, Size(sizeof(controlList1b796c)), &subMenu1b7958, sizeof(subMenu1b7958)};

TextData textData1b79a4 = {0x14b, &font1a7928};

ControlDescription d1b79ac = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b79a4, Size(sizeof(textData1b79a4)), nullptr, 0};

const void* items1b79ec_1[] = {&d1b79ac};

ControlList controlList1b79f0 = {1, items1b79ec_1};

SubMenuData subMenu1b79dc = {3, Number(0), 0x14b, 0x38a5};

ControlDescription d1b79f8 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b79f0, Size(sizeof(controlList1b79f0)), &subMenu1b79dc, sizeof(subMenu1b79dc)};

TextData textData1b7adc = {0x14c, &font1a7928};

ControlDescription d1b7ae4 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7adc, Size(sizeof(textData1b7adc)), nullptr, 0};

const void* items1b7b24_1[] = {&d1b7ae4};

ControlList controlList1b7b28 = {1, items1b7b24_1};

TextData textData1b7a28 = {0x11b9, &font1a7928};

ControlDescription d1b7a30 = {{1, 0x451, 0, 10, 10, 409, 80, 0},
    &textData1b7a28, Size(sizeof(textData1b7a28)), nullptr, 0};

ListData listData1b7a60 = {{0, nullptr}, &d1a84c4};

ControlDescription d1b7a6c = {{2, 0x44f, 0, 30, 42, 409, 183, 0},
    &listData1b7a60, Size(sizeof(listData1b7a60)), nullptr, 0};

const void* items1b7a9c_2[] = {&d1b7a30, &d1b7a6c};

ControlList controlList1b7aa4 = {2, items1b7a9c_2};

ControlDescription d1b7aac = {{0, 0, 0, 75, 139, 429, 225, 0},
    &controlList1b7aa4, Size(sizeof(controlList1b7aa4)), nullptr, 0};

SubMenuData subMenu1b7b14 = {4, &d1b7aac, 0x14c, 0x38a6};

ControlDescription d1b7b30 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b7b28, Size(sizeof(controlList1b7b28)), &subMenu1b7b14, sizeof(subMenu1b7b14)};

TextData textData1b7b60 = {0x14d, &font1a7928};

ControlDescription d1b7b68 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b7b60, Size(sizeof(textData1b7b60)), nullptr, 0};

const void* items1b7ba8_1[] = {&d1b7b68};

ControlList controlList1b7bac = {1, items1b7ba8_1};

SubMenuData subMenu1b7b98 = {5, Number(0), 0x14d, 0x38a7};

ControlDescription d1b7bb4 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b7bac, Size(sizeof(controlList1b7bac)), &subMenu1b7b98, sizeof(subMenu1b7b98)};

const void* items1b83e0_5[] = {&d1b6800, &d1b7974, &d1b79f8, &d1b7b30, &d1b7bb4};

ListData listData1b83f4 = {{5, items1b83e0_5}, &d1a84c4};

ControlDescription d1b8400 = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b83f4, Size(sizeof(listData1b83f4)), nullptr, 0};

SubMenuData subMenu1b8704 = {0, &d1b8400, 0x72, 0x36b3};

ControlDescription d1b6518 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6510, Size(sizeof(controlList1b6510)), &subMenu1b8704, sizeof(subMenu1b8704)};

TextData textData1b6548 = {0x73, &font1a7928};

ControlDescription d1b6550 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6548, Size(sizeof(textData1b6548)), nullptr, 0};

const void* items1b6590_1[] = {&d1b6550};

ControlList controlList1b6594 = {1, items1b6590_1};

SubMenuData subMenu1b6580 = {6, Number(0), 0x73, 0x36b4};

ControlDescription d1b659c = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6594, Size(sizeof(controlList1b6594)), &subMenu1b6580, sizeof(subMenu1b6580)};

TextData textData1b65cc = {0x75, &font1a7928};

ControlDescription d1b65d4 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b65cc, Size(sizeof(textData1b65cc)), nullptr, 0};

const void* items1b6614_1[] = {&d1b65d4};

ControlList controlList1b6618 = {1, items1b6614_1};

SubMenuData subMenu1b6604 = {0xa, Number(0), 0x75, 0x36b5};

ControlDescription d1b6620 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b6618, Size(sizeof(controlList1b6618)), &subMenu1b6604, sizeof(subMenu1b6604)};

TextData textData1b6650 = {0x74, &font1a7928};

ControlDescription d1b6658 = {{1, 1, 0, 3, 2, 426, 25, 0},
    &textData1b6650, Size(sizeof(textData1b6650)), nullptr, 0};

const void* items1b6698_1[] = {&d1b6658};

ControlList controlList1b669c = {1, items1b6698_1};

SubMenuData subMenu1b6688 = {0xb, Number(0), 0x74, 0x36b6};

ControlDescription d1b66a4 = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &controlList1b669c, Size(sizeof(controlList1b669c)), &subMenu1b6688, sizeof(subMenu1b6688)};

// "Power": XShell's own addition (power.cpp). Its three entries, then the
// screen that lists them and the entry that opens it.
ValueItemData rebootItem = {0xf6, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf6)};
ValueItemData quickRebootItem = {0xf7, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf7)};
ValueItemData shutDownItem = {0xf8, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0xf8)};

// Names that start where the other screens' entries do; there is no value.
ControlDescription powerName = {{1, 0x64, 0, 3, 2, 400, 25, 0},
    &ftpNameText, Size(sizeof(ftpNameText)), nullptr, 0};

ControlDescription powerValue = {{1, 0x65, 0, 405, 2, 20, 25, 0},
    &ftpValueText, Size(sizeof(ftpValueText)), nullptr, 0};

const void* powerParts[] = {&powerName, &powerValue};

ControlList powerPartList = {2, powerParts};

ControlDescription rebootEntry = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &powerPartList, Size(sizeof(powerPartList)), &rebootItem, sizeof(rebootItem)};

ControlDescription quickRebootEntry = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &powerPartList, Size(sizeof(powerPartList)), &quickRebootItem, sizeof(quickRebootItem)};

ControlDescription shutDownEntry = {{0, 2, 0x68, 0, 0, 450, 27, 0},
    &powerPartList, Size(sizeof(powerPartList)), &shutDownItem, sizeof(shutDownItem)};

const void* powerItems[] = {&quickRebootEntry, &rebootEntry, &shutDownEntry};

ListData powerListData = {{3, powerItems}, &d1a84c4};

ControlDescription powerList = {{2, 0, 0, 75, 139, 429, 225, 0},
    &powerListData, Size(sizeof(powerListData)), nullptr, 0};

TextData powerText = {0x77, &font1a7928};

ControlDescription powerCaption = {{1, 1, 0, 3, 2, 426, 25, 0},
    &powerText, Size(sizeof(powerText)), nullptr, 0};

const void* powerCaptions[] = {&powerCaption};

ControlList powerCaptionList = {1, powerCaptions};

SubMenuData powerSubMenu = {0, &powerList, 0x77, 0x36b7};

ControlDescription powerEntry = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &powerCaptionList, Size(sizeof(powerCaptionList)), &powerSubMenu, sizeof(powerSubMenu)};

// "System Info": XShell's own addition (system_info.cpp). A name and a reading
// on each line.
ControlDescription infoName = {{1, 0x64, 0, 3, 2, 152, 25, 0},
    &ftpNameText, Size(sizeof(ftpNameText)), nullptr, 0};

ControlDescription infoValue = {{1, 0x65, 0, 160, 2, 267, 25, 0},
    &ftpValueText, Size(sizeof(ftpValueText)), nullptr, 0};

const void* infoParts[] = {&infoName, &infoValue};

ControlList infoPartList = {2, infoParts};

ValueItemData temperatureItem = {0x100, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x100)};

ControlDescription temperatureEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &temperatureItem, sizeof(temperatureItem)};

ValueItemData fanItem = {0x101, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x101)};

ControlDescription fanEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &fanItem, sizeof(fanItem)};

ValueItemData revisionItem = {0x102, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x102)};

ControlDescription revisionEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &revisionItem, sizeof(revisionItem)};

ValueItemData kernelItem = {0x103, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x103)};

ControlDescription kernelEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &kernelItem, sizeof(kernelItem)};

ValueItemData memoryItem = {0x104, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x104)};

ControlDescription memoryEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &memoryItem, sizeof(memoryItem)};

ValueItemData hardDiskItem = {0x105, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x105)};

ControlDescription hardDiskEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &hardDiskItem, sizeof(hardDiskItem)};

ValueItemData gameAddressItem = {0x106, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x106)};

ControlDescription gameAddressEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &gameAddressItem, sizeof(gameAddressItem)};

ValueItemData debugAddressItem = {0x107, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x107)};

ControlDescription debugAddressEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &debugAddressItem, sizeof(debugAddressItem)};

// The list is in the order of the numbers, so this is the last entry whichever
// row it shows.
ValueItemData lastInfoItem = {0x108, 0, {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, Number(0x108)};

ControlDescription lastInfoEntry = {{0, 2, 0x68, 0, 0, 450, 25, 0},
    &infoPartList, Size(sizeof(infoPartList)), &lastInfoItem, sizeof(lastInfoItem)};

const void* infoItems[] = {&temperatureEntry, &fanEntry, &revisionEntry, &kernelEntry, &memoryEntry, &hardDiskEntry, &gameAddressEntry, &debugAddressEntry, &lastInfoEntry};

ListData infoListData = {{9, infoItems}, &d1a84c4};

ControlDescription infoList = {{2, 0, 0, 75, 139, 429, 225, 0},
    &infoListData, Size(sizeof(infoListData)), nullptr, 0};

TextData infoText = {0x78, &font1a7928};

ControlDescription infoCaption = {{1, 1, 0, 3, 2, 426, 25, 0},
    &infoText, Size(sizeof(infoText)), nullptr, 0};

const void* infoCaptions[] = {&infoCaption};

ControlList infoCaptionList = {1, infoCaptions};

SubMenuData infoSubMenu = {0, &infoList, 0x78, 0x36b8};

ControlDescription infoEntry = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &infoCaptionList, Size(sizeof(infoCaptionList)), &infoSubMenu, sizeof(infoSubMenu)};

// "DXT Plugins": XShell's own addition (plugins.cpp). A file name and On or Off
// on each line; SetPluginRows says how many lines there are.
ControlDescription pluginName = {{1, 0x64, 0, 3, 2, 264, 25, 0},
    &ftpNameText, Size(sizeof(ftpNameText)), nullptr, 0};

ControlDescription pluginValue = {{1, 0x65, 0, 272, 2, 175, 25, 0},
    &ftpValueText, Size(sizeof(ftpValueText)), nullptr, 0};

const void* pluginParts[] = {&pluginName, &pluginValue};

ControlList pluginPartList = {2, pluginParts};

#define PLUGIN_ROW(n)                                                                     \
    ValueItemData pluginItem##n = {kFirstPluginId + n, 0,                                  \
        {colour::kText, colour::kWarningText, colour::kLockedText, colour::kLockedText}, 1, \
        Number(kFirstPluginId + n)};                                                       \
    ControlDescription pluginEntry##n = {{0, 2, 0x68, 0, 0, 450, 27, 0},                   \
        &pluginPartList, Size(sizeof(pluginPartList)), &pluginItem##n, sizeof(pluginItem##n)};

PLUGIN_ROW(0)
PLUGIN_ROW(1)
PLUGIN_ROW(2)
PLUGIN_ROW(3)
PLUGIN_ROW(4)
PLUGIN_ROW(5)
PLUGIN_ROW(6)
PLUGIN_ROW(7)
PLUGIN_ROW(8)
PLUGIN_ROW(9)
PLUGIN_ROW(10)
PLUGIN_ROW(11)
PLUGIN_ROW(12)
PLUGIN_ROW(13)
PLUGIN_ROW(14)
PLUGIN_ROW(15)

static_assert(kMaxPlugins == 16);

const void* pluginItems[] = {&pluginEntry0, &pluginEntry1, &pluginEntry2, &pluginEntry3, &pluginEntry4, &pluginEntry5, &pluginEntry6, &pluginEntry7, &pluginEntry8, &pluginEntry9, &pluginEntry10, &pluginEntry11, &pluginEntry12, &pluginEntry13, &pluginEntry14, &pluginEntry15};

ListData pluginListData = {{1, pluginItems}, &d1a84c4};

ControlDescription pluginList = {{2, 0, 0, 75, 139, 429, 225, 0},
    &pluginListData, Size(sizeof(pluginListData)), nullptr, 0};

TextData pluginText = {0x79, &font1a7928};

ControlDescription pluginCaption = {{1, 1, 0, 3, 2, 426, 25, 0},
    &pluginText, Size(sizeof(pluginText)), nullptr, 0};

const void* pluginCaptions[] = {&pluginCaption};

ControlList pluginCaptionList = {1, pluginCaptions};

SubMenuData pluginSubMenu = {0, &pluginList, 0x79, 0x36b9};

ControlDescription pluginsEntry = {{0, 2, 0x66, 0, 0, 429, 27, 0},
    &pluginCaptionList, Size(sizeof(pluginCaptionList)), &pluginSubMenu, sizeof(pluginSubMenu)};

const void* items1b81e4_7[] = {&d1b63bc, &d1b6430, &d1b64a4, &d1b6518, &d1b659c, &d1b6620, &d1b66a4, &infoEntry, &pluginsEntry, &powerEntry};

ListData listData1b8200 = {{10, items1b81e4_7}, &d1a84c4};

ControlDescription d1b820c = {{2, 0, 0, 75, 139, 429, 225, 0},
    &listData1b8200, Size(sizeof(listData1b8200)), nullptr, 0};

SubMenuData subMenu1b86c4 = {0, &d1b820c, 0x64, 0};

}  // namespace

void SetPluginRows(unsigned long count) { pluginListData.children.count = count; }

extern "C" ControlDescription g_toolsDescription[1] = {
    {{0, 2, 0x66, 0, 0, 429, 27, 0},
     &controlList1b6340, Size(sizeof(controlList1b6340)), &subMenu1b86c4, sizeof(subMenu1b86c4)}};

