#ifndef _CITEMPAGE4_
#define _CITEMPAGE4_
#include "resource.h"
#include "PropertyPageExt.h"

class CSubItem;
class CIstoolDoc;
class CItemSheet;


/////////////////////////////////////////////////////////////////////////////
// wegen nicht modalem Property Sheet

class CItemPage4 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemPage4)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);
public:
	BOOL Save();
	CItemPage4();
	~CItemPage4();

	//CItem *item;
	CIstoolDoc *m_pdoc;
	CListCtrl *mylist;
	CItemSheet* m_ps;

	CImageList myImageList;

	void insertSubItem(CSubItem* it, int positon);	
	void updateSubItem(CSubItem* it, int pos);

	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CItemPage4)
	enum { IDD = IDD_ARTIKELVARIANTEN };
	CListCtrl	m_varlist;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemPage4)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemPage4)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkVariantenliste(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLoeschen();
	afx_msg void OnUp();
	afx_msg void OnAb();
	afx_msg void OnClickVariantenliste(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKopieren();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
#endif
