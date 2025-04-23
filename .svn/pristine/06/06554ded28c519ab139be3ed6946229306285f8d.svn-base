// ItemExSheet.h : Header-Datei
//
// Diese Klasse definiert ein benutzerdefiniertes modales Eigenschaftsblatt 
// CItemExSheet.
 
#ifndef __ItemExSheet_H__
#define __ItemExSheet_H__

#include "ItemExPage1.h"
#include "PropertySheetExt.h"

class CItem;
class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// CItemExSheet


class CItemExSheet : public CPropertySheetExt
{
	DECLARE_DYNAMIC(CItemExSheet)

// Konstruktion
public:
	CItemExSheet(CIstoolDoc *d, CWnd* pWndParent = NULL);
	void SetItem(CItem *pItem);

// Attribute
public:
	CItemExPage1 m_Page1;
	CItemExPage2 m_Page2;
	CItemExPage3 m_Page3;
	CString m_VorlagenVerz;
	CItem *m_pitem;
	CIstoolDoc *m_pdoc;

// Operationen
public:
	void SetTitle(CString tit);
	//void Resize(CPropertyPage* sender, int iBorderLeft,
	//					int iBorderTop, int iBorderRight, int iBorderBottom);
	void saveData();
	void setData(BOOL update = FALSE);

	/*void SetAllModified(BOOL bModified = true);
	*/
	BOOL IsModified();

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(CItemExSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CItemExSheet();

// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CItemExSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein oder entfernt sie.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __ItemExSheet_H__
