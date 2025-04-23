#if !defined(AFX_HAENDLERZAHLARTAUSW1_H__3F2149C8_623D_4F0E_AB58_DB291C8B84EC__INCLUDED_)
#define AFX_HAENDLERZAHLARTAUSW1_H__3F2149C8_623D_4F0E_AB58_DB291C8B84EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HaendlerZahlartAusw1.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CHaendlerZahlartAusw 

class CHaendlerData;
class CHaendlerProp;
#include "PropertyPageExt.h"

class CHaendlerZahlartAusw : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CHaendlerZahlartAusw)

protected:

	class CZahlartInfo : public CObject {
	public:
		int nId;
		CString strName;
		BOOL bInitialActive;
		BOOL bActive;
	};
	CTypedPtrList<CObList, CZahlartInfo*> m_zahlarten;

// Konstruktion
public:
	CHaendlerZahlartAusw();
	~CHaendlerZahlartAusw();
	CHaendlerProp *m_pSheet;
	void ResizeCtrls(int width,int height) {}
	void EnableDialog(BOOL show);
	
	void initZahlarten();
	BOOL checkZahlarten();
	BOOL saveZahlarten();
	void resetZahlarten();
	void UpdateDataZahlarten(BOOL bSave = TRUE);

	void UpdateHaendlerAufschlag(int check, int id);

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerZahlartAusw)
	enum { IDD = IDD_HAENDLER_ZAHLAUSW };
	CCheckListBox	m_zahlartlist;
	BOOL m_zahlungsk_immer_anz;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerZahlartAusw)
	public:
	
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerZahlartAusw)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_HAENDLERZAHLARTAUSW1_H__3F2149C8_623D_4F0E_AB58_DB291C8B84EC__INCLUDED_
