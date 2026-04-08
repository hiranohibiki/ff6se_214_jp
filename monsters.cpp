#include "stdafx.h"

#include <string>

#include "monsters.h"
#include "ff3se.h"

// Uncomment this to get the modified version
//#define MODIFIED

#ifdef MODIFIED
#define MODIFY(a, b) (b)
#else 
#define MODIFY(a, b) (a)
#endif

Monsters monsters;

static void setFallbackMonsterName(int index, char* name, size_t size)
{
	if (index < 384)
	{
		sprintf_s(name, size, "Monster %03d", index);
		return;
	}

	static const char* esperNames[] = {
		"Ramuh", "Ifrit", "Shiva", "Siren", "Terrato", "Shoat", "Maduin",
		"Bismark", "Stray", "Palidor", "Tritoch", "Odin", "Raiden",
		"Bahamut", "Alexander", "Crusader", "Ragnarok", "Kirin",
		"Zoneseek", "Carbunkl", "Phantom", "Sraphim", "Golem",
		"Unicorn", "Fenrir", "Starlet", "Phoenix"
	};

	const int esperIndex = index - 384;
	if (esperIndex >= 0 && esperIndex < ARRAYSIZE(esperNames))
	{
		sprintf_s(name, size, "%s", esperNames[esperIndex]);
	}
	else
	{
		sprintf_s(name, size, "Esper %02d", esperIndex);
	}
}

static wchar_t decodeFF6JChar(BYTE value)
{
	static const wchar_t table[256] = {
		0x0000, 0x000A, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013,
		0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013,
		0x30D0, 0x3070, 0x30D3, 0x3073, 0x30D6, 0x3076, 0x30D9, 0x3079, 0x30DC, 0x307C, 0x30AC, 0x304C, 0x30AE, 0x304E, 0x30B0, 0x3050,
		0x30B2, 0x3052, 0x30B4, 0x3054, 0x30B6, 0x3056, 0x30B8, 0x3058, 0x30BA, 0x305A, 0x30BC, 0x305C, 0x30BE, 0x305E, 0x30C0, 0x3060,
		0x30C2, 0x3062, 0x30C5, 0x3065, 0x30C7, 0x3067, 0x30C9, 0x3069, 0x30F4, 0x30D1, 0x3071, 0x30D4, 0x3074, 0x30D7, 0x3077, 0x30DA,
		0x307A, 0x30DD, 0x307D, 0xFF10, 0xFF11, 0xFF12, 0xFF13, 0xFF14, 0xFF15, 0xFF16, 0xFF17, 0xFF18, 0xFF19, 0xFF2D, 0xFF28, 0xFF30,
		0x30CF, 0x306F, 0x30D2, 0x3072, 0x30D5, 0x3075, 0x30D8, 0x3078, 0x30DB, 0x307B, 0x30AB, 0x304B, 0x30AD, 0x304D, 0x30AF, 0x304F,
		0x30B1, 0x3051, 0x30B3, 0x3053, 0x30B5, 0x3055, 0x30B7, 0x3057, 0x30B9, 0x3059, 0x30BB, 0x305B, 0x30BD, 0x305D, 0x30BF, 0x305F,
		0x30C1, 0x3061, 0x30C4, 0x3064, 0x30C6, 0x3066, 0x30C8, 0x3068, 0x30A6, 0x3046, 0x30A2, 0x3042, 0x30A4, 0x3044, 0x30A8, 0x3048,
		0x30AA, 0x304A, 0x30CA, 0x306A, 0x30CB, 0x306B, 0x30CC, 0x306C, 0x30CD, 0x306D, 0x30CE, 0x306E, 0x30DE, 0x307E, 0x30DF, 0x307F,
		0x30E0, 0x3080, 0x30E1, 0x3081, 0x30E2, 0x3082, 0x30E9, 0x3089, 0x30EA, 0x308A, 0x30EB, 0x308B, 0x30EC, 0x308C, 0x30ED, 0x308D,
		0x30E4, 0x3084, 0x30E6, 0x3086, 0x30E8, 0x3088, 0x30EF, 0x308F, 0x30F3, 0x3093, 0x30F2, 0x3092, 0x30C3, 0x3063, 0x30E3, 0x3083,
		0x30E5, 0x3085, 0x30E7, 0x3087, 0x30A1, 0x30FC, 0x30A3, 0x2026, 0x30A5, 0x0021, 0x30A7, 0x003F, 0x30A9, 0x3001, 0x002F, 0x003A,
		0x300C, 0x300D, 0x3002, 0x002B, 0x2191, 0x2192, 0x3013, 0x00D7, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013,
		0x30FB, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013,
		0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013, 0x3013
	};

	return table[value];
}

static void appendWideAsAnsi(std::string& text, wchar_t wideChar)
{
	if (wideChar == 0)
	{
		return;
	}

	wchar_t wideText[2] = { wideChar, 0 };
	char buffer[8];
	const int len = WideCharToMultiByte(932, 0, wideText, -1, buffer, sizeof(buffer), NULL, NULL);
	if (len > 1)
	{
		text.append(buffer, len - 1);
	}
}

static std::string decodeFF6JText(const BYTE* bytes, int length)
{
	std::string text;

	for (int i = 0; i < length; ++i)
	{
		if (bytes[i] == 0x00 || bytes[i] == 0xFF)
		{
			continue;
		}

		if (bytes[i] == 0x01)
		{
			break;
		}

		appendWideAsAnsi(text, decodeFF6JChar(bytes[i]));
	}

	return text;
}
/*************************************/
Monsters::Monsters(void)
{

	maxTileSize = MODIFY(226240, 291776);
	maxMoldSize = MODIFY(2780, 5128);

	numMonsImages = -1;
}

/*************************************/
//Deallocates memory used by Monsters
void Monsters::cleanup(void)
{
	int i;

	SAFE_DELETE(molds8);
	SAFE_DELETE(molds16);

	for (i = 0; i < 450; i++)
		SAFE_DELETE(image[i].graphicsData);
}

/*************************************/
//Calculates the amount of space the images need in the ROM
long Monsters::calcROMSize(void)
{
	int i;
	long size = 0;

	for (i = 0; i < numMonsImages; i++)
		if (image[i].used)
			size += image[i].ROMsize;

	return size;
}

/*************************************/
//Removese unused Images and Mold data
void Monsters::compress(void)
{
	int i;

	for (i = 0; i < numMonsImages; i++)
	{
		if (!imageUsed(i))
		{
			removeImage(i);
		}
	}

	for (i = 0; i < numMolds8; i++)
	{
		if (!moldUsed(i, 0))
		{
			removeMold(i, 0);
			i--;
		}
	}
	for (i = 0; i < numMolds16; i++)
	{
		if (!moldUsed(i, 1))
		{
			removeMold(i, 1);
			i--;
		}
	}
}

/*************************************/
//Returns the amount of free room for monsters in the ROM
int Monsters::getFreeRoom(void)
{
	return maxTileSize - calcROMSize();
}

/*************************************/
//Returns Monster # num
Monster* Monsters::getMonster(int num)
{
	return &(monster[num]);
}

/*************************************/
//Returns true if image #num is used by atleast one monster
bool Monsters::imageUsed(int num)
{
	int i;

	for (i = 0; i < 415; i++)
	{
		if (monster[i].getImageNum() == num)
			return true;
	}

	return false;
}

/*************************************/
//Loads the graphics for all 415 monsters and convert them to Bitmaps
void Monsters::loadMonsGraphics(int handle)
{
	BYTE *ptr;
	int i;

	BYTE specs[415][5];

	_lseek(handle, headerAdjust(0x127200), SEEK_SET);

	_read(handle, specs, 415 * 5);

	ptr = (BYTE *)&specs;

	for (i = 0; i < 415; i++)
	{
		monster[i].loadStats(ptr);
		ptr += 5;
	}

	_lseek(handle, headerAdjust(MODIFY(0x297200, 0x320200)), SEEK_SET);

	graphics = (BYTE *)malloc(MODIFY(0x49000, 0x59000));
	_read(handle, graphics, MODIFY(0x39000, 0x49000));

	for (i = 0; i < 415; i++)
	{
		monster[i].loadGraphics();
	}

}

/*************************************/
//Loads all the mold configurations for the monsters
void Monsters::loadMonsMolds(int handle)
{
	USHORT num;
	int address1, address2;
	BYTE *ptr, *ptr2;
	BYTE c;
	int i, y, k;

	int address3 = headerAdjust(MODIFY(0x12B500, 0x31BE23));

	_lseek(handle, headerAdjust(MODIFY(0x12AA20, 0x31AA20)), SEEK_SET);

	_read(handle, &num, 2);
	address1 = mem2ROM(num + MODIFY(0xD20000, 0xF10000));
	_read(handle, &num, 2);
	address2 = mem2ROM(num + MODIFY(0xD20000, 0xF10000));

	moldData = (BYTE *)malloc(maxMoldSize);
	_lseek(handle, address1, SEEK_SET);
	_read(handle, moldData, address3 - address1 + 1);

	ptr = moldData;

	numMolds8 = (address2 - address1 + 1) / 8;

	numMolds16 = (address3 - address2 + 1) / 32;

	SAFE_DELETE(molds8);
	SAFE_DELETE(molds16);

	molds8 = (BYTE *)malloc(numMolds8 * 64);
	molds16 = (BYTE *)malloc(numMolds16 * 256);

	ptr2 = molds8;
	for (i = 0; i < numMolds8; i++)
	{
		for (y = 0; y < 8; y++)
		{
			c = *(ptr++);

			*(ptr2++) = (c & 0x80) >> 7;
			*(ptr2++) = (c & 0x40) >> 6;
			*(ptr2++) = (c & 0x20) >> 5;
			*(ptr2++) = (c & 0x10) >> 4;
			*(ptr2++) = (c & 0x08) >> 3;
			*(ptr2++) = (c & 0x04) >> 2;
			*(ptr2++) = (c & 0x02) >> 1;
			*(ptr2++) = (c & 0x01) >> 0;
		}
	}

	ptr2 = molds16;

	for (i = 0; i < numMolds16; i++)
	{
		for (y = 0; y < 16; y++)
		{
			for (k = 0; k < 2; k++)
			{
				c = *(ptr++);

				*(ptr2++) = (c & 0x80) >> 7;
				*(ptr2++) = (c & 0x40) >> 6;
				*(ptr2++) = (c & 0x20) >> 5;
				*(ptr2++) = (c & 0x10) >> 4;
				*(ptr2++) = (c & 0x08) >> 3;
				*(ptr2++) = (c & 0x04) >> 2;
				*(ptr2++) = (c & 0x02) >> 1;
				*(ptr2++) = (c & 0x01) >> 0;
			}
		}
	}

}

/*************************************/
//Loads the names of all 415 monsters
void Monsters::loadMonsNames(int handle)
{
	BYTE *temp;
	BYTE *ptr;
	char name[21];
	int i, j;
	int monsterNameAddress = headerAdjust(0x0FCA00);
	int monsterNameLength = 8;
	int esperNameAddress = headerAdjust(0x2D770E);
	int esperNameLength = 8;

	if (romVersion == RomVersion::FF3U)
	{
		monsterNameAddress = headerAdjust(0x0FCA00);
		monsterNameLength = 8;
		esperNameAddress = headerAdjust(0x2D770E);
		esperNameLength = 8;
	}

	temp = (BYTE *)malloc(384 * 10);

	_lseek(handle, monsterNameAddress, SEEK_SET);

	_read(handle, temp, 384 * monsterNameLength);

	ptr = temp;

	for (i = 0; i < 384; i++)
	{
		ZeroMemory(name, 21);
		if (isJapaneseRom())
		{
			std::string decoded = decodeFF6JText(ptr, monsterNameLength);
			if (decoded.empty())
			{
				setFallbackMonsterName(i, name, sizeof(name));
			}
			else
			{
				strncpy_s(name, sizeof(name), decoded.c_str(), _TRUNCATE);
			}
		}
		else
		{
			memcpy(name, ptr, monsterNameLength);
			for (j = 0; j < monsterNameLength; j++)
			{
				name[j] = tileChar(name[j]);
			}
			for (j = monsterNameLength - 1; (j >= 0) && (name[j] == ' '); j--)
			{
				name[j] = 0;
			}

			if (name[0] == 0 || strchr(name, '?') != NULL)
			{
				setFallbackMonsterName(i, name, sizeof(name));
			}
		}

		monster[i].setName(name);
		ptr += monsterNameLength;
	}

	//Read in Esper names
	_lseek(handle, esperNameAddress, SEEK_SET);
	for (i = 384; i < 411; i++)
	{
		ZeroMemory(name, 21);
		_read(handle, temp, esperNameLength);
		if (isJapaneseRom())
		{
			std::string decoded = decodeFF6JText(temp, esperNameLength);
			if (decoded.empty())
			{
				setFallbackMonsterName(i, name, sizeof(name));
			}
			else
			{
				strncpy_s(name, sizeof(name), decoded.c_str(), _TRUNCATE);
			}
		}
		else
		{
			for (j = 0; j < esperNameLength; j++)
			{
				name[j] = tileChar(temp[j]);
			}
			for (j = esperNameLength - 1; (j >= 0) && (name[j] == ' '); j--)
			{
				name[j] = 0;
			}

			if (name[0] == 0 || strchr(name, '?') != NULL)
			{
				setFallbackMonsterName(i, name, sizeof(name));
			}
		}

		monster[i].setName(name);
	}

	SAFE_DELETE(temp);
}

/*************************************/
//Loads all 768 monster palettes
void Monsters::loadMonsPals(int handle)
{
	BYTE c1, c2;
	int i, j;
	BYTE *temp;
	BYTE *ptr;

	temp = (BYTE *)malloc(12288);

	_lseek(handle, headerAdjust(0x127A20), SEEK_SET);

	_read(handle, temp, 12288);

	ptr = temp;

	for (i = 0; i < 768; i++)
	{
		for (j = 0; j < 8; j++)
		{
			c1 = *(ptr++);
			c2 = *(ptr++);

			monsPals[i][j] = getRGBTRIPLE(c1, c2);

		}
	}

	SAFE_DELETE(temp);
}

/*************************************/
//Loads graphics for all 415 monsters from the ROM passed as filename
//returns true on success, false if an error occured
bool Monsters::loadMonsters(char *filename)
{
	int handle;
	int i;

	handle = _open(filename, O_BINARY | O_RDWR);
	if (handle == -1)
		return false;

	numMonsImages = -1;

	for (i = 0; i < 450; i++)
	{
		image[i].graphicsData = NULL;
		image[i].used = true;
		image[i].offset = -1;		//Mark all offsets as empty
	}
	image[0].offset = 0;

	loadMonsPals(handle);
	loadMonsNames(handle);
	loadMonsMolds(handle);

	loadMonsGraphics(handle);

	_close(handle);

	numMonsImages++;					//Account for image numbers starting at 0

	numMolds16 = -1;					//Count actual number of molds16

	for (i = 0; i < 415; i++)
	{
		if (monster[i].getSize() == 1)
			if (monster[i].getMoldNum() > numMolds16)
				numMolds16 = monster[i].getMoldNum();
	}

	numMolds16++;

	//Make sure all monsters use most efficient mold
	for (i = 0; i < 415; i++)
	{
		monster[i].getNewMold();
		monster[i].createImage();
	}

	return true;
}

/*************************************/
//Compares all bytes of mold1 and mold2
//Size determines if it's a mold16 or mold8
//Returns true if they are identical molds
bool moldcmp(BYTE *mold1, BYTE *mold2, BYTE size)
{
	int len;
	int x, y;

	len = (size == 0) ? 8 : 16;

	for (y = 0; y < len; y++)
		for (x = 0; x < len; x++)
			if (*(mold1++) != *(mold2++))
				return false;

	return true;
}


/*************************************/
//Delete image # num and shifts the other images down accordingly
void Monsters::removeImage(int num)
{
	image[num].used = false;
}

/*************************************/
//Deletes mold #num and shifts the other molds down accordingly
void Monsters::removeMold(int num, BYTE size)
{
	int i;

	if (size == 0)
	{
		numMolds8--;
		for (i = num; i < numMolds8; i++)
		{
			memcpy(&molds8[i * 64], &molds8[(i + 1) * 64], 64);
		}
		molds8 = (BYTE *)realloc(molds8, (numMolds8) * 64);
	}
	else
	{
		numMolds16--;
		for (i = num; i < numMolds16; i++)
		{
			memcpy(&molds16[i * 256], &molds16[(i + 1) * 256], 256);
		}
		molds16 = (BYTE *)realloc(molds16, (numMolds16) * 256);
	}

	for (i = 0; i < 415; i++)
	{
		if ((monster[i].getMoldNum() > num) && (monster[i].getSize() == size))
			monster[i].decreaseMold();
	}

}

/*************************************/
//Saves the mold data to the ROM
void Monsters::saveMolds(int handle)
{
	USHORT address;
	BYTE *ptr;
	int i, y, j;
	BYTE val;

	_lseek(handle, headerAdjust(MODIFY(0x12AA20, 0x31AA20)), SEEK_SET);

	address = (SHORT)0xA824;			//Write offset of molds8 data

	_write(handle, &address, 2);

	_lseek(handle, headerAdjust(MODIFY(0x12AA24, 0x31AA24)), SEEK_SET);

	//Write molds8 data
	ptr = molds8;
	for (i = 0; i < numMolds8; i++)
	{
		for (y = 0; y < 8; y++)
		{
			val = 0;

			for (j = 0; j < 8; j++)
			{
				if (*(ptr++))
					val += BIT(7 - j);
			}
			_write(handle, &val, 1);
		}
	}

	address = _tell(handle) - headerAdjust(MODIFY(0x120200, 0x310200));	//Determine offset of mold16 data
	_lseek(handle, headerAdjust(MODIFY(0x12AA22, 0x31AA22)), SEEK_SET);
	_write(handle, &address, 2);
	_lseek(handle, headerAdjust(MODIFY(0x120200, 0x310200)) + address, SEEK_SET);

	//Write molds16 data
	ptr = molds16;
	for (i = 0; i < numMolds16; i++)
	{
		for (y = 0; y < 16; y++)
		{
			val = 0;

			for (j = 0; j < 8; j++)
				if (*(ptr++))
					val += BIT(7 - j);
			_write(handle, &val, 1);

			val = 0;

			for (j = 0; j < 8; j++)
				if (*(ptr++))
					val += BIT(7 - j);
			_write(handle, &val, 1);
		}
	}
}

/*************************************/
//Saves the monster data to the ROM
bool Monsters::saveMonsters(char *filename)
{
	int handle;
	int moldsize;

	if (calcROMSize() > maxTileSize)
	{
		MessageBox(NULL, "Not enough room in ROM to save the monster data. You must delete one or more monster images before saving.", ff3seTitle, MB_OK | MB_ICONWARNING);
		return false;
	}

	//Try to make sure images display correctly in ff3usme
	if ((numMolds8 < 128) && (numMolds16 < 54))
		numMolds8 = 128;

	moldsize = numMolds8 * 8 + numMolds16 * 32;

	if (moldsize > maxMoldSize)
	{
		MessageBox(NULL, "Too much mold data", ff3seTitle, MB_OK | MB_ICONWARNING);
		return false;
	}

	handle = _open(filename, O_BINARY | O_RDWR);
	if (handle == -1)
	{
		MessageBox(NULL, "Error saving monster data", ff3seTitle, MB_OK | MB_ICONWARNING);
		return false;
	}

	saveTiles(handle);
	saveMolds(handle);
	savePals(handle);
	saveSpecs(handle);

	_close(handle);

	return true;
}

/*************************************/
//Saves the palette data to the ROM
void Monsters::savePals(int handle)
{
	int i, j;
	BYTE c1, c2;

	_lseek(handle, headerAdjust(0x127A20), SEEK_SET);

	for (i = 0; i < 768; i++)
	{
		for (j = 0; j < 8; j++)
		{
			//			c1 = monsPals[i][j].rgbtRed / 8;
			//			c1 += ((monsPals[i][j].rgbtGreen / 8) & 0x07) << 5;
			//			c2 = ((monsPals[i][j].rgbtGreen / 8) & 0x18) >> 3;
			//			c2 += (monsPals[i][j].rgbtBlue / 8) << 2;

			getIntPal(monsPals[i][j], &c1, &c2);

			_write(handle, &c1, 1);
			_write(handle, &c2, 1);
		}
	}
}

/*************************************/
//Saves the monster specs data to the ROM
void Monsters::saveSpecs(int handle)
{
	int i;

	_lseek(handle, headerAdjust(0x127200), SEEK_SET);

	for (i = 0; i < 415; i++)
	{
		monster[i].saveSpecs(handle);
	}
}

/*************************************/
//Saves the tile data to the ROM
void Monsters::saveTiles(int handle)
{
	_lseek(handle, headerAdjust(MODIFY(0x297200, 0x320200)), SEEK_SET);

	for (int i = 0; i < numMonsImages; i++)
	{
		if (image[i].used)
		{
			image[i].offset = (_tell(handle) - headerAdjust(MODIFY(0x297200, 0x320200))) / 8;
			_write(handle, image[i].graphicsData, image[i].ROMsize);
		}
	}
}

/*************************************/
//Updates all the monster Bitmaps from their image data
void Monsters::updateMonsters(void)
{
	int i;

	for (i = 0; i < 411; i++)
	{
		monster[i].createBitmap();
	}
}

/*************************************/
//Returns true if any Monster uses the mold passed in, false otherwise
bool Monsters::moldUsed(int num, BYTE size)
{
	bool used = false;
	int i;

	for (i = 0; (i < numMonsImages) && (used == false); i++)
	{
		if ((image[i].mold == num) && (image[i].size == size) && (image[i].used))
			used = true;
	}

	return used;
}

/*************************************/
//Calculates the number of tiles in a mold
int numTiles(BYTE *ptr, BYTE size)
{
	int num = 0;
	int x, y;

	for (y = 0; y < size; y++)
		for (x = 0; x < size; x++)
			num += *(ptr++);

	return num;
}

