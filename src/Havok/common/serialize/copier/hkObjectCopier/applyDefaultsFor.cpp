#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"


int objectCopier_calcCArraySize(const hkClassMember* member);

// src: PC_PDB_2019 0x1419cb360
hkResult applyDefaultsFor(const hkClass& klass, const hkClassMember& member, int memberIndex, hkStreamWriter* writer)
{
	hkResult result = klass.getDefault(memberIndex, writer);
	if (member.getType() == hkClassMember::TYPE_STRUCT)
	{
		const hkClass* structClass = member.getClass();
		if (structClass)
		{
			int arraySize = objectCopier_calcCArraySize(&member);
			for (int i = 0; i < arraySize; ++i)
			{
				for (int j = 0; j < structClass->getNumMembers(); ++j)
				{
					if (applyDefaultsFor(*structClass, structClass->getMember(j), j, writer) == HK_SUCCESS)
					{
						result = HK_SUCCESS;
					}
				}
			}
		}
	}
	return result;
}
