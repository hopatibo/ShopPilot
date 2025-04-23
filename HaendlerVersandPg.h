#ifndef AFX_HaendlerVersandPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_HaendlerVersandPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_

// HaendlerVersandPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CHaendlerVersandPg 
class CHaendlerData;
class CHaendlerProp;
#include "PropertyPageExt.h"
#include "resource.h"

class CHaendlerVersandPg : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CHaendlerVersandPg)

// Konstruktion
public:
	CHaendlerVersandPg();
	~CHaendlerVersandPg();
	CHaendlerProp *m_pSheet;
	void ResizeCtrls(int width,int height) {}
	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerVersandPg)
	enum { IDD = IDD_HAENDLER_VERSAND };
	COleCurrency	m_versandkbetrag;
	COleCurrency	m_versandkbis;
	BOOL	m_vesand_immer_anz;
	CString	m_versandtext;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerVersandPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerVersandPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnSetActive();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_HaendlerVersandPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
