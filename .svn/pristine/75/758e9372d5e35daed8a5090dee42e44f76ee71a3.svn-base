#pragma once
#include "atltime.h"


// CAuftraege_bis_loeschen_dlg-Dialogfeld

class CAuftraege_bis_loeschen_dlg : public CDialog
{
	DECLARE_DYNAMIC(CAuftraege_bis_loeschen_dlg)

public:
	CAuftraege_bis_loeschen_dlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CAuftraege_bis_loeschen_dlg();

// Dialogfelddaten
	enum { IDD = IDD_AUFTRAEGE_BIS_LOESCHEN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CTime m_bis_loeschen;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
};
