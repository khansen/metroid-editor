#include <algorithm>
#include <cassert>
#include <cstring>
#include <iterator>

// Minimal state for the original editor routines, with a synthetic ROM.
struct Area {
    unsigned ROMofs, structptrofs, roomptrofs, sprpos2ptrofs, frame2ptrofs, macroofs;
};
Area Areas[] = {{0x10, 0x8001, 0x8005, 0x8009, 0x800d, 0x8100}};
unsigned char rom[0x20000], *fileptr = rom;
unsigned char NameTable[32 * 30], AttribTable[64], defpalnum;

#include "../build/editor.inc"

static void test_tables()
{
    // Include a bank offset, nonzero index and odd table addresses.
    for (int i = 0; i < 4; ++i) {
        rom[0x13 + 4 * i] = 0x20 + i;
        rom[0x14 + 4 * i] = 0x82;
    }
    assert(GetStructPointer(1, 0) == rom + 0x230);
    assert(GetRoomPointer(1, 0) == rom + 0x231);
    assert(GetSpritePosPointer(1, 0) == rom + 0x232);
    assert(GetFramePointer(1, 0) == rom + 0x233);
    unsigned char room[] = {1, 0, 0xfd, 0xff, 2};
    assert(GetRoomSize(room) == 4);
    assert(GetRoomSize(room + 3) == 1);
}

static void test_palette()
{
    static_assert(sizeof NESPalette == 64 * 4);
    unsigned char indices[32] = {1, 0xc1};
    unsigned char pixels[128];
    indices[31] = 0xff;
    NESPalToRGB(pixels, indices);
    const unsigned char expected[] = {143, 27, 39, 0, 143, 27, 39, 0, 117, 117, 117, 0};
    assert(std::equal(std::begin(expected), std::end(expected), pixels));
    for (int i = 124; i < 128; ++i)
        assert(pixels[i] == 0);
}

static void test_draw()
{
    // Two blocks horizontally and one on the next row, indented one block.
    const unsigned char structure[] = {2, 1, 2, 0x11, 2, 0xff};
    const unsigned char blocks[] = {1, 2, 3, 4, 5, 6, 7, 8};
    std::copy(std::begin(structure), std::end(structure), rom + 0x230);
    std::copy(std::begin(blocks), std::end(blocks), rom + 0x114);
    for (int i = 0; i < 4; ++i)
        rom[0x1f004 + i] = static_cast<unsigned char>(~(3 << (2 * i)));
    unsigned char object[] = {0, 1, 2};
    AttribTable[0] = 0x55;
    DrawStruct(object, 0);
    assert(NameTable[0] == 1 && NameTable[1] == 2 && NameTable[2] == 5);
    assert(NameTable[32] == 3 && NameTable[33] == 4 && NameTable[35] == 8);
    assert(NameTable[64] == 0 && NameTable[66] == 5 && NameTable[99] == 8);
    assert(AttribTable[0] == 0x9a); // untouched lower-left quadrant
    std::fill(std::begin(NameTable), std::end(NameTable), 0);
    object[0] = 0xef; // only the first block fits at the bottom right
    DrawStruct(object, 0);
    assert(NameTable[959] == 4);
    assert(std::count(std::begin(NameTable), std::end(NameTable), 0) == 956);
}

int main()
{
    test_tables();
    test_palette();
    test_draw();
}
