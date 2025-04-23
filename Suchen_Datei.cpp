// Suchen_Datei.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Suchen_Datei.h"
#include ".\suchen_datei.h"


// CSuchen_Datei-Dialogfeld

IMPLEMENT_DYNAMIC(CSuchen_Datei, CDialog)
CSuchen_Datei::CSuchen_Datei(CWnd* pParent /*=NULL*/)
	: CDialog(CSuchen_Datei::IDD, pParent)
	, m_dateiname(_T(""))
{
}

CSuchen_Datei::~CSuchen_Datei()
{
}

void CSuchen_Datei::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_DATEINAME, m_dateiname);
}


BEGIN_MESSAGE_MAP(CSuchen_Datei, CDialog)
	ON_EN_CHANGE(IDC_DATEINAME, OnEnChangeDateiname)
END_MESSAGE_MAP()


// CSuchen_Datei-Meldungshandler

void CSuchen_Datei::OnEnChangeDateiname()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CDialog::OnInitDialog() außer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	// TODO:  Fügen Sie hier Ihren Code für die Kontrollbenachrichtigungsbehandlung ein.
}
