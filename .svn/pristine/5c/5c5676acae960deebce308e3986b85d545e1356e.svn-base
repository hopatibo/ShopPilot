// TextEditorPopup.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include ".\texteditorpopup.h"
#include "util.h"
#include "istooldoc.h"


// CTextEditorPopup-Dialogfeld

IMPLEMENT_DYNAMIC(CTextEditorPopup, CDialog)
CTextEditorPopup::CTextEditorPopup(CString *pText, CIstoolDoc* pDoc, CString strTitle, CWnd* pParent /*=NULL*/)
	: CResizeDialog(CTextEditorPopup::IDD, pParent)
{
	m_pText = pText;
	m_strTitle = strTitle;
	m_pDoc = pDoc;
}

CTextEditorPopup::~CTextEditorPopup()
{
}

void CTextEditorPopup::DoDataExchange(CDataExchange* pDX)
{
	CResizeDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TEXT, m_text);
}


BEGIN_MESSAGE_MAP(CTextEditorPopup, CResizeDialog)
	ON_COMMAND(ID_EINSTELLUNGEN_ZEILENUMBRUCH, OnEinstellungenZeilenumbruch)
	ON_BN_CLICKED(IDC_BTN_PREVIEW, OnBnClickedBtnPreview)
	ON_COMMAND(ID_EDIT_TECOPY, OnCopy)
	ON_COMMAND(ID_EDIT_TECUT, OnCut)
	ON_COMMAND(ID_EDIT_TEPASTE, OnPaste)
END_MESSAGE_MAP()


// CTextEditorPopup-Meldungshandler

BOOL CTextEditorPopup::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_TAB) {
			return m_text.PreTranslateMessage(pMsg);
		}
	}
	return CResizeDialog::PreTranslateMessage(pMsg);
}

BOOL CTextEditorPopup::OnInitDialog()
{
	CResizeDialog::OnInitDialog();

	this->SetWindowText(m_strTitle);

	// Normales Menü
	m_pMenu = new CMenu();
	m_pMenu->LoadMenu(IDR_MENUTEXTEDITOR);
	
	CMenu* pmenu = GetMenu();
	pmenu->AppendMenu(MF_POPUP, (UINT)m_pMenu->GetSubMenu(0)->m_hMenu, "Einstellungen");

	

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition
	SetResize(IDC_TEXT, SZ_RESIZE(1));
	SetResize(IDC_BTN_PREVIEW, SZ_VERREPOS(1));
	SetResize(IDOK, SZ_REPOS(1));
	SetResize(IDCANCEL, SZ_REPOS(1));

	CResizeDialog::LoadPlacement(this);

	// Zeilenumbruch aktivieren
	m_text.SetTargetDevice(NULL, 0);

	CFont font;
	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));       // zero out structure
	lf.lfHeight = 16;                      // request a 12-pixel-height font
	strcpy_s(lf.lfFaceName, "Courier New");        // request a face name "Arial"
	VERIFY(font.CreateFontIndirect(&lf));  // create the font

	m_text.SetFont(&font);

	m_text.SetSel(0,0);
	m_text.ReplaceSel(*m_pText);

	m_text.SetModify(FALSE);

	return TRUE;
}

CString CTextEditorPopup::GetText() {
	CString res = "";
	m_text.SetSel(0,-1);

	res = m_text.GetSelText();
	
	int start = -1;
	while ((start = res.Find("\r", start+1)) != -1) {
		res.Insert(start+1, "\n");
	}

	return res;
}

void CTextEditorPopup::OnOK()
{
	SetModify(m_text.GetModify());
	*m_pText = GetText();

	CResizeDialog::SavePlacement(this);
	CResizeDialog::OnOK();
}

INT_PTR CTextEditorPopup::DoModal()
{
	return CResizeDialog::DoModal();
}

void CTextEditorPopup::OnCancel()
{
	CResizeDialog::SavePlacement(this);
	CResizeDialog::OnCancel();
}

void CTextEditorPopup::OnEinstellungenZeilenumbruch()
{
	// Get the popup menu which contains the "Test" menu item.
	CMenu* mmenu = GetMenu();
	CMenu* submenu = mmenu->GetSubMenu(1);

	// Check the state of the "Test" menu item. Check the menu item
	// if it is currently unchecked. Otherwise, uncheck the menu item
	// if it is not currently checked.
	UINT state = submenu->GetMenuState(ID_EINSTELLUNGEN_ZEILENUMBRUCH, MF_BYCOMMAND);
	ASSERT(state != 0xFFFFFFFF);

	if (state & MF_CHECKED) {
		submenu->CheckMenuItem(ID_EINSTELLUNGEN_ZEILENUMBRUCH, MF_UNCHECKED | MF_BYCOMMAND);
		m_text.SetTargetDevice(NULL, 1);
	} else {
		submenu->CheckMenuItem(ID_EINSTELLUNGEN_ZEILENUMBRUCH, MF_CHECKED | MF_BYCOMMAND);
		m_text.SetTargetDevice(NULL, 0);
	}
}

void CTextEditorPopup::OnBnClickedBtnPreview()
{
	// File abspeichern
	CString tempdir = m_pDoc->m_shop.m_Catalog;//CUtil::GetSystemTempDir();
	CString pathname = tempdir + "\\" + "_temppreview.html";
	CStdioFile f;
	f.Open(pathname, CFile::modeCreate | CFile::modeWrite);
	f.WriteString(GetText());
	f.Close();
	CUtil::StartProgram(CUtil::GetHTMLBrowser(), tempdir, "\""+pathname+"\"");
}

void CTextEditorPopup::OnCopy()
{
	m_text.Copy();
}

void CTextEditorPopup::OnCut()
{
	m_text.Cut();
}

void CTextEditorPopup::OnPaste()
{
	m_text.Paste();
}
