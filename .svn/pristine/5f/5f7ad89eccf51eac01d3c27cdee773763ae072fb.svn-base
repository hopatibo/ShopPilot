#ifndef _CITEMPAGE3_
#define _CITEMPAGE3_
#include "resource.h"
#include "PropertyPageExt.h"
#include "clickablestatic.h"

class CItemSheet;
class CIstoolDoc;

class CItemPage3 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemPage3)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);

	
	CItemPage3();
	~CItemPage3();
	void UpdateListbox(); 
	CItemSheet* m_ps;
	CIstoolDoc *m_pdoc;
	void EnableDialog(BOOL show);

	// Dialogfelddaten
	//{{AFX_DATA(CItemPageOld3)
	enum { IDD = IDD_ARTIKELZUSATZ };
	CString	m_ztext;
	CString	m_listbox1;
	CString	m_listbox2;
	CClickableStatic m_ctrlE1;
	//}}AFX_DATA	;


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemPage3)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemPage3)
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
	afx_msg void OnStnClickedE1();
	CString m_seo_url;
};
#endif