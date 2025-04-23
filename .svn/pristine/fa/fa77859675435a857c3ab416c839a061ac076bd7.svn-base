#ifndef _CITEMPAGE5_
#define _CITEMPAGE5_
#include "resource.h"
#include "PropertyPageExt.h"
#include "clickablestatic.h"

class CItemSheet;
class CIstoolDoc;

class CItemPage5 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemPage5)

// Konstruktion

public:
	void ResizeCtrls(int width,int height);

	CItemPage5();
	~CItemPage5();
	CItemSheet* m_ps;
	//CItem *item;
	CIstoolDoc *m_pdoc;
	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CItemPage5)
	enum { IDD = IDD_ARTIKELSTAFFEL };
	CString	m_ergaenz3;
	CString	m_ergaenz4;
	CString	m_stafp1;
	CString	m_stafp2;
	CString	m_stafp3;
	CString	m_stafp4;
	CString	m_stafm1;
	CString	m_stafm2;
	CString	m_stafm3;
	CString	m_stafm4;
	CClickableStatic m_ctrlE1;
	CClickableStatic m_ctrlE2;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemPage5)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemPage5)
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnSetfocusDescription4();
 	afx_msg void OnSetfocusDescription5();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	CBitmap m_bmpActive, m_bmpInactive;
public:
	afx_msg void OnStnClickedE1();
	afx_msg void OnStnClickedE2();
};
#endif