#ifndef AFX_HaendlerImpressumPg_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_HaendlerImpressumPg_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_

// HaendlerImpressumPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CHaendlerImpressumPg 
class CHaendlerData;
class CHaendlerProp;
#include "PropertyPageExt.h"

class CHaendlerImpressumPg : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CHaendlerImpressumPg)

// Konstruktion
public:
	CHaendlerImpressumPg();
	~CHaendlerImpressumPg();
	CHaendlerProp *m_pSheet;
	void ResizeCtrls(int width,int height) {}
	void EnableDialog(BOOL show);

	CString m_VorlagenVerz;

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerImpressumPg)
	enum { IDD = IDD_HAENDLER_IMPRESSUM };
	CString m_impdatei;
	CString m_impressum;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerImpressumPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerImpressumPg)
	afx_msg void OnVorlAusw2();
	afx_msg void OnEditvorlage2();
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnSetActive();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_HaendlerVersandPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
