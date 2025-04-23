// GraphikObj.cpp: Implementierung der Klasse CGraphikObj.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VFGraphikObj.h"
#include "../catobj.h"
#include "../shop.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////
//IMPLEMENT_DYNAMIC(CVFGraphikObj, CObject)
IMPLEMENT_SERIAL( CVFGraphikObj, CObject , VERSIONABLE_SCHEMA | SCHEMA)
CVFGraphikObj::CVFGraphikObj()
{
	m_pPrevSeite = NULL;
}

CVFGraphikObj::~CVFGraphikObj()
{

}

BOOL CVFGraphikObj::IsSelected()
{
	return m_IsSelected;
}

void CVFGraphikObj::SetSelected(BOOL Selektiert)
{
	m_IsSelected = Selektiert;
}

void CVFGraphikObj::Serialize(CArchive &ar) {
	if (ar.IsStoring() == TRUE) {
		ar << m_pPrevSeite;
		ar << m_Punkt1;
		ar << m_Punkt2;
	} else {
		ar >> m_pPrevSeite;
		ar >> m_Punkt1;
		ar >> m_Punkt2;
	}
}
