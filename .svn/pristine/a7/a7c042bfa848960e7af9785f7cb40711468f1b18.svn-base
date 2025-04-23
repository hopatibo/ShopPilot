#pragma once
#include "resource.h"
#include "PropertyPageExt.h"
#include "clickablestatic.h"
#include "cximage\ximage.h"
class CIstoolDoc;
class CItemSheet;

class CItemPage1 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemPage1)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);

	void BuilSteuersatzCombo(); 


	int selectedSteuersatz;

	CItemPage1();
	~CItemPage1();

	CString m_VorlagenVerz;
	CIstoolDoc *m_pdoc;
	CItemSheet *m_ps;

	BOOL m_bPictureAutoGenImg;
	nsCxImage::CxImage m_cxiPreviewImage;

	void EnableDialog(BOOL show);
	void updateAutoGenImageCtrls(BOOL bShow = TRUE);
	void showPreviewImage();

// Dialogfelddaten
	//{{AFX_DATA(CItemPageOld1)
	enum { IDD = IDD_ARTIKEL };
	CComboBoxExt m_steuersatz;
	CString	m_description;
	CString	m_idnr;
	CString	m_picture;
	CString	m_price;
	CString	m_ergaenz1;
	CString	m_ergaenz2;
	CClickableStatic m_ctrlE1;
	CClickableStatic m_ctrlE2;
	CClickableStatic m_ctrlE3;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CItemPage1)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemPage1)
	afx_msg void OnBildAusw();
	afx_msg void OnEditbild();
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnSetfocusDescription();
	afx_msg void OnSetfocusDescription2();
	afx_msg void OnSetfocusDescription3();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelendokSteuersatz();
	afx_msg void OnStnClickedE1();
	afx_msg void OnStnClickedE2();
	afx_msg void OnStnClickedE3();

protected:
	CBitmap m_bmpActive, m_bmpInactive;
public:
	afx_msg void OnBnClickedChkAutogenimg();
	afx_msg void OnBnClickedAutoGenImageInfo();
};
