#include "Dolphin/gd.h"
#include "Dolphin/os.h"

/**
 * Writes the commands that set the vertex descriptor into the current display list.
 * `attrList` says how each vertex attribute is supplied (none, direct or indexed) and ends with GX_VA_NULL.
 * Attributes it leaves out are off, except the position, which defaults to GX_DIRECT.
 */
void GDSetVtxDescv(GXVtxDescList* attrList)
{
	u32 normalCount   = 0; // 0: none, 1: normal, 2: normal, binormal and tangent
	u32 colorCount    = 0;
	u32 texCoordCount = 0;
	u32 posMtxIdx     = 0;
	u32 texMtxIdxMask = 0; // one bit per texture matrix index
	u32 posType       = GX_DIRECT;
	u32 normalType    = 0;
	u32 color0Type    = 0;
	u32 color1Type    = 0;
	u32 tex0Type      = 0;
	u32 tex1Type      = 0;
	u32 tex2Type      = 0;
	u32 tex3Type      = 0;
	u32 tex4Type      = 0;
	u32 tex5Type      = 0;
	u32 tex6Type      = 0;
	u32 tex7Type      = 0;

	while (attrList->mAttr != GX_VA_NULL) {
		switch (attrList->mAttr) {
		case GX_VA_PNMTXIDX:
			posMtxIdx = attrList->mType;
			break;
		case GX_VA_TEX0MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x1 | attrList->mType;
			break;
		case GX_VA_TEX1MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x2 | attrList->mType << 1;
			break;
		case GX_VA_TEX2MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x4 | attrList->mType << 2;
			break;
		case GX_VA_TEX3MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x8 | attrList->mType << 3;
			break;
		case GX_VA_TEX4MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x10 | attrList->mType << 4;
			break;
		case GX_VA_TEX5MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x20 | attrList->mType << 5;
			break;
		case GX_VA_TEX6MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x40 | attrList->mType << 6;
			break;
		case GX_VA_TEX7MTXIDX:
			texMtxIdxMask = texMtxIdxMask & ~0x80 | attrList->mType << 7;
			break;

		case GX_VA_POS:
			posType = attrList->mType;
			break;
		case GX_VA_NRM:
			if (attrList->mType != GX_NONE) {
				normalCount = 1;
				normalType  = attrList->mType;
			}
			break;
		case GX_VA_NBT:
			if (attrList->mType != GX_NONE) {
				normalCount = 2;
				normalType  = attrList->mType;
			}
			break;
		case GX_VA_CLR0:
			color0Type = attrList->mType;
			colorCount += (color0Type != GX_NONE);
			break;
		case GX_VA_CLR1:
			color1Type = attrList->mType;
			colorCount += (color1Type != GX_NONE);
			break;
		case GX_VA_TEX0:
			tex0Type = attrList->mType;
			texCoordCount += (tex0Type != GX_NONE);
			break;
		case GX_VA_TEX1:
			tex1Type = attrList->mType;
			texCoordCount += (tex1Type != GX_NONE);
			break;
		case GX_VA_TEX2:
			tex2Type = attrList->mType;
			texCoordCount += (tex2Type != GX_NONE);
			break;
		case GX_VA_TEX3:
			tex3Type = attrList->mType;
			texCoordCount += (tex3Type != GX_NONE);
			break;
		case GX_VA_TEX4:
			tex4Type = attrList->mType;
			texCoordCount += (tex4Type != GX_NONE);
			break;
		case GX_VA_TEX5:
			tex5Type = attrList->mType;
			texCoordCount += (tex5Type != GX_NONE);
			break;
		case GX_VA_TEX6:
			tex6Type = attrList->mType;
			texCoordCount += (tex6Type != GX_NONE);
			break;
		case GX_VA_TEX7:
			tex7Type = attrList->mType;
			texCoordCount += (tex7Type != GX_NONE);
			break;

		case GX_POS_MTX_ARRAY:
		case GX_NRM_MTX_ARRAY:
		case GX_TEX_MTX_ARRAY:
		case GX_LIGHT_ARRAY:
			break;
		}
		attrList++;
	}

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_FIFO_CMD_LOAD_CP_REG);
	__GDCheckOverflowed(1);
	__GDWriteU8(GX_CP_REG_VCD_LO);
	__GDCheckOverflowed(4);
	__GDWriteU32(posMtxIdx | texMtxIdxMask << 1 | posType << 9 | normalType << 11 | color0Type << 13 | color1Type << 15);

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_FIFO_CMD_LOAD_CP_REG);
	__GDCheckOverflowed(1);
	__GDWriteU8(GX_CP_REG_VCD_HI);
	__GDCheckOverflowed(4);
	__GDWriteU32(tex0Type | tex1Type << 2 | tex2Type << 4 | tex3Type << 6 | tex4Type << 8 | tex5Type << 10 | tex6Type << 12
	             | tex7Type << 14);

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_FIFO_CMD_LOAD_XF_REG);
	__GDCheckOverflowed(2);
	__GDWriteU16(0); // number of registers to load, minus one
	__GDCheckOverflowed(2);
	__GDWriteU16(GX_XF_REG_INVERTEXSPEC);
	__GDCheckOverflowed(4);
	__GDWriteU32(colorCount | normalCount << 2 | texCoordCount << 4);
}

/**
 * Writes the commands that set a vertex attribute's array (its address and the bytes between two elements) to the
 * current display list. GDSetArrayRaw does the same with a physical address.
 */
void GDSetArray(GXAttr attr, const void* data, u8 stride)
{
	u32 arrayIndex; // the array registers start at GX_VA_POS; NBT shares the normals' array
	if (attr == GX_VA_NBT) {
		arrayIndex = GX_VA_NRM - GX_VA_POS;
	} else {
		arrayIndex = attr - GX_VA_POS;
	}

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_CMD_LOAD_CP_REG);
	__GDCheckOverflowed(1);
	__GDWriteU8(arrayIndex + GX_CP_REG_ARRAYBASE);
	__GDCheckOverflowed(4);
	__GDWriteU32(OSCachedToPhysical(data));

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_CMD_LOAD_CP_REG);
	__GDCheckOverflowed(1);
	__GDWriteU8(arrayIndex + GX_CP_REG_ARRAYSTRIDE);
	__GDCheckOverflowed(4);
	__GDWriteU32(stride);
}

/**
 * Writes to the current display list the commands that set where the vertex array of `attr` is and the size of
 * its elements, like GXSetArray. `data` is written as is, unlike GDSetArray's
 * pointer; J3DShape passes 0 for an attribute that has no array.
 */
void GDSetArrayRaw(GXAttr attr, u32 data, u8 stride)
{
	u32 arrayIndex; // the hardware counts its arrays from the position's

	if (attr == GX_VA_NBT) {
		// Normals with binormals and tangents share the normals' array.
		arrayIndex = GX_VA_NRM - GX_VA_POS;
	} else {
		arrayIndex = attr - GX_VA_POS;
	}

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_FIFO_CMD_LOAD_CP_REG);
	__GDCheckOverflowed(1);
	__GDWriteU8(arrayIndex + GX_CP_REG_ARRAYBASE);
	__GDCheckOverflowed(4);
	__GDWriteU32(data);

	__GDCheckOverflowed(1);
	__GDWriteU8(GX_FIFO_CMD_LOAD_CP_REG);
	__GDCheckOverflowed(1);
	__GDWriteU8(arrayIndex + GX_CP_REG_ARRAYSTRIDE);
	__GDCheckOverflowed(4);
	__GDWriteU32(stride);
}
