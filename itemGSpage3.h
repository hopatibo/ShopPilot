#ifndef _CITEMPAGE3_GS_
#define _CITEMPAGE3_GS_
#include "resource.h"
#include "PropertyPageExt.h"

class CItemSheet;
class CIstoolDoc;

class CItemGSPage3 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGSPage3)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);

	
	CItemGSPage3();
	~CItemGSPage3();
	void UpdateListbox(); 
	CItemSheet* m_ps;
	CIstoolDoc *m_pdoc;
	void EnableDialog(BOOL show);

	// Dialogfelddaten
	//{{AFX_DATA(CItemGSPageOld3)
	enum { IDD = IDD_ARTIKELZUSATZ };
	CString	m_ztext;
	CString	m_listbox1;
	CString	m_listbox2;
	CString m_seo_url;
	//}}AFX_DATA	;


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGSPage3)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGSPage3)
	virtual BOOL OnInitDialog();
	afx_msg void OnCloseupListbox1();
	afx_msg void OnCloseupListbox2();
	afx_msg void OnChange();
	afx_msg void OnEditupdateListbox1();
	afx_msg void OnEditupdateListbox2();
	afx_msg void OnSetfocusZtext();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnCbnSelendokListbox1();
	afx_msg void OnCbnSelendokListbox2();
};
#endif