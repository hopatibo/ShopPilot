// ItemSheet.h : Header-Datei
//
// Diese Klasse definiert ein benutzerdefiniertes modales Eigenschaftsblatt 
// CItemSheet.
 
#ifndef __ITEMSHEET_H__
#define __ITEMSHEET_H__

#include "propertysheetext.h"
#include "ItemPage1.h"
#include "ItemPage2.h"
#include "ItemPage3.h"
#include "ItemPage4.h"
#include "ItemPage5.h"
#include "ItemPage6.h"

#include "ItemGSPage1.h"
#include "ItemGSPage2.h"
#include "ItemGSPage3.h"
#include "ItemGSPage4.h"
#include "ItemGSPage5.h"
#include "ItemGSPage6.h"



#include <comdef.h>

class CItem;
class CIstoolDoc;
class CFlatListCtrl;
class CFileObj;

/////////////////////////////////////////////////////////////////////////////
// CItemSheet

class CItemSheet : public CPropertySheetExt
{
	DECLARE_DYNAMIC(CItemSheet)
	 
// Konstruktion
public:
	CItemSheet(CIstoolDoc *d, CWnd* pWndParent = NULL);
public:
	CItemPage1 m_Page1;
	CItemPage2 m_Page2;
	CItemPage3 m_Page3;
	CItemPage4 m_Page4;
	CItemPage5 m_Page5;
	CItemPage6 m_Page6;

	CItemGSPage1 m_GSPage1;
	CItemGSPage2 m_GSPage2;
	CItemGSPage3 m_GSPage3;
	CItemGSPage4 m_GSPage4;
	CItemGSPage5 m_GSPage5;
	CItemGSPage6 m_GSPage6;


	CString m_VorlagenVerz;
private:
	CItem *item;
	int m_itemtype; // 0 Artikel, 1 Gutschein
public:
	CIstoolDoc *m_pdoc;

	void SetTitle(CString tit);

	int index;

	// Operationen
public:
	BOOL saveData();				// Daten speichern
	void setData(BOOL update, BOOL init);	// Daten einlesen, bei Init keine Window Operationen

	void SetText(_bstr_t text);		// String aus Editor in aktives
									// Feld schreiben
	CString GetText();
	void showAutoGenImageInfos(CString strField);

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(CItemSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung 
public:

	//void SetAllModified(BOOL bModified = true);
	void SetItem(CItem *pItem);
	BOOL IsModified();
	
	

	CEdit* m_pEdit;

	CItem* GetItem();
	virtual ~CItemSheet();

// Generierte Nachrichtenzuordnungsfunktionen
protected:
	CRect m_RectPage;
	//{{AFX_MSG(CItemSheet)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


class CSubItemBuf {
public:
	CSubItem *ps; 
	CString IdNr;
	CString Price;
	CString Description;
	CString Staffel;
	CString ItemRef;
	CSubItemBuf* next ;
	CSubItemBuf* prev ;
};


/////////////////////////////////////////////////////////////////////////////

#endif	// __ITEMSHEET_H__
