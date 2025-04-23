#ifndef AFX_HaendlerSonstPg_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_HaendlerSonstPg_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_

// HaendlerSonstPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CHaendlerSonstPg 
class CHaendlerData;
class CHaendlerProp;
#include "PropertyPageExt.h"

class CHaendlerSonstPg : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CHaendlerSonstPg)

// Konstruktion
public:
	CHaendlerSonstPg();
	~CHaendlerSonstPg();
	CHaendlerProp *m_pSheet;
	void ResizeCtrls(int width,int height) {}
	void EnableDialog(BOOL show);

	CString m_VorlagenVerz;

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerSonstPg)
	enum { IDD = IDD_HAENDLER_SONST };
	BOOL	m_ust_immer_anz;
	BOOL	m_ust_netto_preise;
	CString m_bestelldaten_vorl;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerSonstPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerSonstPg)
	afx_msg void OnVorlAusw2();
	afx_msg void OnEditvorlage2();
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CString m_defuser;
	virtual BOOL OnSetActive();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_HaendlerVersandPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
