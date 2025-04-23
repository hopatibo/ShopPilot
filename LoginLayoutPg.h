#ifndef AFX_LoginLayoutPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_LoginLayoutPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_

// LoginLayoutPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CLoginLayoutPg 
class CPage;

class CLoginLayoutPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CLoginLayoutPg)

// Konstruktion
public:
	CLoginLayoutPg(CPage *myp = NULL);
	~CLoginLayoutPg();
	CString m_VorlagenVerz;
	CPage* page;

// Dialogfelddaten
	//{{AFX_DATA(CLoginLayoutPg)
	enum { IDD = IDD_LOGINLAYOUT };
	CString	m_template;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CLoginLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CLoginLayoutPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditvorlage();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


#endif
