#ifndef _CITEMPAGE2_
#define _CITEMPAGE2_
#include "resource.h"
#include "PropertyPageExt.h"
#include "clickablestatic.h"

class CItemSheet;

class CItemPage2 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemPage2)

// Konstruktion

public:
	void ResizeCtrls(int width,int height);

	
	CItemPage2();
	~CItemPage2();

	CString m_VorlagenVerz;
	//CItem *item;
	void EnableDialog(BOOL show);
	CItemSheet* m_ps;

	BOOL m_bDPictureAutoGenImg;
	void updateAutoGenImageCtrls(BOOL bShow = TRUE);

// Dialogfelddaten
	//{{AFX_DATA(CItemPage2)
	enum { IDD = IDD_ARTIKELDETAILX };
	CString	m_detailtext;
	CString	m_dpicture;
	CString	m_template;
	CClickableStatic m_ctrlE1;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemPage2)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemPage2)
	afx_msg void OnBildAusw();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditicon();
	afx_msg void OnEditvorlage();
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnSetfocusDetailtext();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnStnClickedE1();
	afx_msg void OnBnClickedChkAutogenimg();
	afx_msg void OnBnClickedAutoGenImageInfo();
};
#endif