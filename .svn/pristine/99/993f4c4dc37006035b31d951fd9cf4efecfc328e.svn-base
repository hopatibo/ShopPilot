#pragma once
#include "afx.h"
#include "FlatListCtrl.h"

class CItem;
class CItemEx;
class CPage;
class CIstoolDoc;
class CFrame;
class CHaendlerData;
class CPageEx;
class CUserData;

/*
	Basisklasse für CFlatListCtrl in CIstoolMView und CFilesMissingDlg

	Erzeugt eine Liste von Dateien mit Objektinfos und Icons auf Basis einer Dateisuche in 
	allen internen Objekten wie Artikel, Seiten, etc.
*/


class CFilesFlatListCtrl :
	public CFlatListCtrl
{
public:
	CFilesFlatListCtrl(void);
	~CFilesFlatListCtrl(void);

	CString ConvSlashesToBackslashes(CString str);


	// Dient zur Speicherung der benötigten Daten, die als ItemData hinterlegt werden.
	typedef struct _TSearchItem {
		CPage* pPage;
		CItem* pItem;
		CItemEx* pItemEx;			// Subkat-Artikel
		CFrame* pFrame;
		CHaendlerData* pHaendler;
		CPageEx* pPageEx;

		BOOL bTabs;
		BOOL bAufschlag;
		BOOL bMakro;
	} TSearchItem;

	void InsertNewItem(CString strCol1, CString strCol2, CString strCol3, int image,
								   CItem* pItem, CItemEx* pItemEx, CPage* pPage, CFrame* pFrame,
								   BOOL bTabs, BOOL bAufschlag, BOOL bMakro,
								   CHaendlerData* pHaendler, CPageEx* pPageEx, CUserData* pUser = NULL);

	void FindObjWithFile(CString toSearch);
	void UpdateColumnWidths();


	DECLARE_MESSAGE_MAP()
	
};
