#pragma once
#include "afx.h"

//#define SCHEMA_DBIMPORT_PROFILE 153		// Schema für die Profile des DB-Imports
//#define SCHEMA_DBIMPORT_PROFILE 154		// Benutzerdefinierte Felder (Artikel,Kunden,Aufträge(Kopf))
//#define SCHEMA_DBIMPORT_PROFILE 155		// Benutzerdefinierte Felder (Aufträge(Positionen))
//#define SCHEMA_DBIMPORT_PROFILE 156		// Subkatalog-Seiten
//#define SCHEMA_DBIMPORT_PROFILE 157		// Händlerimport
//#define SCHEMA_DBIMPORT_PROFILE 158		// Händlerimport korrigiert
//#define SCHEMA_DBIMPORT_PROFILE 159		// Zuordnung ben. Felder für Subkatalogartikel korrigiert
#define SCHEMA_DBIMPORT_PROFILE 160			// Benutzertyp kann importiert werden


class CShop;
class CCatAttribName;
class CCatAttribNameList;

class CImportProfile :
	public CObject
{
public:
	CImportProfile(CShop* pshop);
	~CImportProfile(void);

	BOOL SaveImportProfile(CString filename = "");
	BOOL RestoreImportProfile(CString filename = "");

protected:
	int SerializeExtraAttribs(CArchive* ar, CCatAttribNameList* pCANList, CString mode);
	int SerializeExtraAttribs_Merch(CArchive* ar, CCatAttribNameList* pCANList, CString mode);

	CShop* m_pShop;
};
