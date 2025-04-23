#ifndef AFX_HaendlerRabattPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_HaendlerRabattPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_

// HaendlerRabattPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CHaendlerRabattPg 
class CHaendlerData;
class CHaendlerProp;
#include "PropertyPageExt.h"
#include "resource.h"

class CHaendlerRabattPg : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CHaendlerRabattPg)

// Konstruktion
public:
	CHaendlerRabattPg();
	~CHaendlerRabattPg();
	CHaendlerProp *m_pSheet;
	void ResizeCtrls(int width,int height) {}
	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerRabattPg)
	enum { IDD = IDD_HAENDLER_RABATT };
	BOOL	m_rabattimmeranz;
	COleCurrency	m_rabattab;
	float	m_rabattsatz;
	CString	m_rabatttext;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerRabattPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerRabattPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnSetActive();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_HaendlerRabattPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
