#ifndef _CITEMPAGE2_GS_
#define _CITEMPAGE2_GS_
#include "resource.h"
#include "PropertyPageExt.h"

class CItemSheet;

class CItemGSPage2 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemGSPage2)

// Konstruktion

public:
	void ResizeCtrls(int width,int height);

	
	CItemGSPage2();
	~CItemGSPage2();

	CString m_VorlagenVerz;
	//CItem *item;
	void EnableDialog(BOOL show);
	CItemSheet* m_ps;

// Dialogfelddaten
	//{{AFX_DATA(CItemGSPage2)
	enum { IDD = IDD_ARTIKELDETAILX};
	CString	m_detailtext;
	CString	m_dpicture;
	CString	m_template;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemGSPage2)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemGSPage2)
	afx_msg void OnBildAusw();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditicon();
	afx_msg void OnEditvorlage();
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnSetfocusDetailtext();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
#endif