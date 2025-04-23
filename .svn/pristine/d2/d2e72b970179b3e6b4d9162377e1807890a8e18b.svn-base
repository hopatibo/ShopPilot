// TabDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "TabDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CTabDlg 

#include "shop.h"
#include "istooldoc.h"

CTabDlg::CTabDlg(CShop* pShop, CIstoolDoc* pDoc, CWnd* pParent /*=NULL*/)
	: CDialog(CTabDlg::IDD, pParent)
{
	ASSERT(pShop);
	ASSERT(pDoc);
	m_pDoc = pDoc;
	m_pShop = pShop;
	m_strPreview = "";
	m_pBrowser = NULL;
}


void CTabDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_TEMPLATES, m_comboTemps);
	//DDX_Control(pDX, IDC_BROWSER, m_Browser);
}


BEGIN_MESSAGE_MAP(CTabDlg, CDialog)
	ON_CBN_CLOSEUP(IDC_COMBO_TEMPLATES, OnCloseupComboTemplates)
	ON_CBN_SELCHANGE(IDC_COMBO_TEMPLATES, OnSelchangeComboTemplates)
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CTabDlg 

int CTabDlg::DoModal() 
{
	int ret = CDialog::DoModal();

	// Zuletzt erzeugtes Preview File löschen
	if (!m_strPreview.IsEmpty()) DeleteFile(m_strPreview);
	return ret;
}

#include "util.h"

BOOL CTabDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_pBrowser = new CHTMLView();
	CRect r;
	GetWindowRect(&r);
	ScreenToClient(&r);
	r.left += 10;
	r.right -= 10;
	r.top += 70;
	r.bottom -= 60;
	m_pBrowser->Create(NULL, "", WS_VISIBLE | WS_CHILD, r, this, 1);
	m_pBrowser->EnableWindow(FALSE);

	m_strCurTemp = "";

	m_lTemplates.RemoveAll();
	m_comboTemps.ResetContent();
	
	m_strTempDir = CUtil::GetProgDir();
	m_strTempDir = m_strTempDir.Left(m_strTempDir.ReverseFind('\\') + 1);
	m_strTempDir += "template\\tab";
	CFileFind ff;
	if (!ff.FindFile(m_strTempDir)) {
		BOOL res = CreateDirectory(m_strTempDir, NULL);
		ASSERT(res);
	}

	m_strTempDir += "\\";

	BOOL res = ff.FindFile(m_strTempDir + "*.*");
	while (res) {
		res = ff.FindNextFile();
		if (ff.IsDirectory() && !ff.IsDots()) {
			m_lTemplates.AddTail("abs:" + ff.GetFilePath());
		}
	}
	ff.Close();

	POSITION pos = m_lTemplates.GetHeadPosition();
	while (pos) {
		CString cur_tmpl = m_lTemplates.GetAt(pos);
		cur_tmpl = cur_tmpl.Right(cur_tmpl.GetLength() - cur_tmpl.ReverseFind('\\') - 1);
		int index = m_comboTemps.AddString(cur_tmpl);
		m_comboTemps.SetItemData(index, (long)pos);
		m_lTemplates.GetNext(pos);
	}
	m_comboTemps.InsertString(0, "(Aktuelles Design)");
	m_comboTemps.InsertString(0, "(Keine Tabs verwenden)");
	m_bFirstTemplate = TRUE;
	if (!m_pShop->m_strTabCurrentTemplateDir.IsEmpty()) {
		
		m_bFirstTemplate = FALSE;
	}
	//	CFileFind ff;

	m_comboTemps.SetCurSel(1);
	if (!ff.FindFile(GetFullPath(m_pShop->m_strTabCurrentTemplateDir))) {
		m_pShop->m_strTabCurrentTemplateDir = "";
	}

	m_strCurTemp = m_pShop->m_strTabCurrentTemplateDir;
	
#ifdef _DEBUG
	
#endif
	OnSelchangeComboTemplates();
		/*if (ff.FindFile(m_pShop->m_strTabCurrentTemplateDir)) {
			m_strCurTemp = m_pShop->m_strTabCurrentTemplateDir;
			for (int index = 0; index < m_comboTemps.GetCount(); index++) {
				CString temp = m_lTemplates.GetAt((POSITION) m_comboTemps.GetItemData(index));
				if (temp.CompareNoCase(m_strCurTemp) == 0) {
					m_comboTemps.SetCurSel(index);
					LoadTemplate(m_strCurTemp);
					ShowPreview();
					break;
				}
			}			
		}*/
	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CTabDlg::OnCloseupComboTemplates() 
{
	
}

void CTabDlg::OnSelchangeComboTemplates() 
{
	int index = m_comboTemps.GetCurSel();
	if (index == 0) {
		ShowNoPreview();
	} else if (index == 1) {
		m_strCurTemp = m_pShop->m_strTabCurrentTemplateDir;
		if (m_strCurTemp.IsEmpty()) {
			ShowNoPreview();
		} else {
			LoadCurTemplate();
			ShowPreview();
		}
	} else {
		//GetDlgItem(IDC_STATIC_NODESIGN)->ShowWindow(SW_HIDE);
//		m_pBrowser->MoveWindow(&m_rBrowser);
		POSITION pos = (POSITION) m_comboTemps.GetItemData(index);
		m_strCurTemp = m_lTemplates.GetAt(pos);
		LoadTemplate(m_strCurTemp);
		ShowPreview();
	}
}


// Arial, Helvetica, sans-serif
// Times New Roman, Times, serif
// Courier New, Courier, mono
// Verdana, Arial, Helvetica, sans-serif
void CTabDlg::LoadTemplate(CString dir)
{
	dir = GetFullPath(dir);

	CStdioFile f;
	dir = dir + "\\";
	if (!f.Open(dir + "tab.cfg", CFile::modeRead)) return;

	m_fileTab_left		= dir + "tab_left.gif"; 
	m_fileTab_left_a	= dir + "tab_left_act.gif"; 
	m_fileTab_topleft	= dir + "tab_topleft.gif";
	m_fileTab_topleft_a	= dir + "tab_topleft_act.gif";
	m_fileTab_top		= dir + "tab_top.gif";
	m_fileTab_top_a		= dir + "tab_top_act.gif";
	m_fileTab_topright	= dir + "tab_topright.gif";
	m_fileTab_topright_a= dir + "tab_topright_act.gif";
	m_fileTab_right		= dir + "tab_right.gif";
	m_fileTab_right_a	= dir + "tab_right_act.gif";

	CString temp;

	while (f.ReadString(temp)) {
		if (!temp.Find("=")) continue;
		CString l = temp.Left(temp.Find("="));
		l.TrimRight();
		CString val = temp.Right(temp.GetLength() - temp.Find("=") - 1);
		val.TrimLeft();
		if (l.CompareNoCase("font-face") == 0) {
			m_strTabFontname = val;
		}
		if (l.CompareNoCase("font-size") == 0) {
			m_strTabFontsize = val;
		}
		if (l.CompareNoCase("font-color") == 0) {
			m_strTabFontcolor = val;
		}
		if (l.CompareNoCase("bgcolor") == 0) {
			m_strTabBgcolor = val;
		}
		if (l.CompareNoCase("font-face[active]") == 0) {
			m_strTabFontname_a = val;
		}
		if (l.CompareNoCase("font-size[active]") == 0) {
			m_strTabFontsize_a = val;
		}
		if (l.CompareNoCase("font-color[active]") == 0) {
			m_strTabFontcolor_a = val;
		}
		if (l.CompareNoCase("bgcolor[active]") == 0) {
			m_strTabBgcolor_a = val;
		}
		// Neu 16.10.2003
		if (l.CompareNoCase("height") == 0) {
			m_strTabHeight = val;
		}
		if (l.CompareNoCase("width-left") == 0) {
			m_strTabWidthLeft = val;
		}
		if (l.CompareNoCase("width-right") == 0) {
			m_strTabWidthRight = val;
		}
	}

	f.Close();
}

BOOL CTabDlg::CheckTemplate()
{
	return TRUE;
}

void CTabDlg::ShowPreview()
{
	// Wenn vorher schon mal ein Preview File angelegt wurde, 
	// dieses jetzt löschen!
	if (!m_strPreview.IsEmpty()) DeleteFile(m_strPreview);

	TRY
	{
		/*<table cellspacing="0" height="100%" style="border: 0px; padding: 0px">
	  <tr>
		<td style="padding: 0px"><img src="$TD[1*2+$m]" width="$TD[19]" height="$TD[18]"></td>	
		<td style="padding: 0px"><img src="$TD[2*2+$m]" width="100%" height="$TD[18]"></td>
		<td style="padding: 0px"><img src="$TD[3*2+$m]" width="$TD[20]" height="$TD[18]"></td>
	  </tr>
	  <tr>
		<td height="100%" style="padding: 0px"><img src="$TD[0+$m]" height="100%" width="$TD[19]"></td>
		<td height="100%" bgcolor="$TD[5*2+$m]" style="padding: 0px; padding-bottom: 10px"><a href="!XXPATH!?show$ppagenr[$page_tabs[$tabcnt]],$key"><span style="font-family: $TD[6*2+$m]; font-size: $TD[7*2+$m]; color: $TD[8*2+$m];">$ptitle[$page_tabs[$tabcnt]]</span></a></td>
		<td height="100%" style="padding: 0px"><img src="$TD[4*2+$m]" height="100%" width="$TD[20]"></td>
	  </tr> </table>
	  */
		CStdioFile f(GetFullPath(m_strCurTemp) + "\\temp.html",
			CFile::modeCreate | CFile::modeWrite | CFile::typeText );

		m_strPreview = GetFullPath(m_strCurTemp) + "\\temp.html";
	
		CString html = "";
		
		html = "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01 Transitional//EN\">\n\
<html><head><title>Unbenanntes Dokument</title>\n\
<meta http-equiv=\"Content-Type\" content=\"text/html; charset=iso-8859-1\">\n\
</head><body>\n";	// Head

		html += "<table align=\"center\" cellspacing=\"0\" cellpadding=\"0\" style=\"padding: 0px; margin: 0px;\">\n<tr>";
	
		//-- ---------------------------------------- 1. Reiter --
		html += "<td height=\"100%\" style=\"padding: 0px; margin: 0px\"> \n\
	<table cellspacing=\"0\" height=\"100%\" style=\"border: 0px; padding: 0px\">\n\
	<tr>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topleft + "\" width=\""+m_strTabWidthLeft+"\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_top + "\" width=\"100%\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topright + "\" width=\""+m_strTabWidthRight+"\" height=\""+m_strTabHeight+"\"></td>\n\
	</tr>\n\
	<tr>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_left + "\" height=\"100%\" width=\""+m_strTabWidthLeft+"\"></td>\n\
	  <td height=\"100%\" bgcolor=\"" + /**/ m_strTabBgcolor + "\" style=\"padding: 0px; padding-bottom: 10px\"><span style=\"font-family: "+m_strTabFontname+"; font-size: "+m_strTabFontsize+"; color: "+m_strTabFontcolor+";\"><b>Tab1</b></span></td>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_right + "\" height=\"100%\" width=\""+m_strTabWidthRight+"\"></td>\n\
	</tr> \n\
        </table>\n\
      </td>\n";

		//-- ---------------------------------------- 2. Reiter -- AKTIV
		html += "<td height=\"100%\" style=\"padding: 0px; margin: 0px\"> \n\
	<table cellspacing=\"0\" height=\"100%\" style=\"border: 0px; padding: 0px\">\n\
	<tr>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topleft_a + "\" width=\""+m_strTabWidthLeft+"\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_top_a + "\" width=\"100%\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topright_a + "\" width=\""+m_strTabWidthRight+"\" height=\""+m_strTabHeight+"\"></td>\n\
	</tr>\n\
	<tr>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_left_a + "\" height=\"100%\" width=\""+m_strTabWidthLeft+"\"></td>\n\
	  <td height=\"100%\" bgcolor=\"" + /**/ m_strTabBgcolor_a + "\" style=\"padding: 0px; padding-bottom: 10px\"><span style=\"font-family: "+m_strTabFontname_a+"; font-size: "+m_strTabFontsize_a+"; color: "+m_strTabFontcolor_a+";\"><b>Tab2</b></span></td>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_right_a + "\" height=\"100%\" width=\""+m_strTabWidthRight+"\"></td>\n\
	</tr> \n\
        </table>\n\
      </td>\n";
		
		//-- ---------------------------------------- 3. Reiter -->
		html += "<td height=\"100%\" style=\"padding: 0px; margin: 0px\"> \n\
	<table cellspacing=\"0\" height=\"100%\" style=\"border: 0px; padding: 0px\">\n\
	<tr>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topleft + "\" width=\""+m_strTabWidthLeft+"\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_top + "\" width=\"100%\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topright + "\" width=\""+m_strTabWidthRight+"\" height=\""+m_strTabHeight+"\"></td>\n\
	</tr>\n\
	<tr>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_left + "\" height=\"100%\" width=\""+m_strTabWidthLeft+"\"></td>\n\
	  <td height=\"100%\" bgcolor=\"" + /**/ m_strTabBgcolor + "\" style=\"padding: 0px; padding-bottom: 10px\"><span style=\"font-family: "+m_strTabFontname+"; font-size: "+m_strTabFontsize+"; color: "+m_strTabFontcolor+";\"><b>Tab3</b></span></td>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_right + "\" height=\"100%\" width=\""+m_strTabWidthRight+"\"></td>\n\
	</tr> \n\
        </table>\n\
      </td>\n";

		//-- ---------------------------------------- 4. Reiter --
		html += "<td height=\"100%\" style=\"padding: 0px; margin: 0px\"> \n\
	<table cellspacing=\"0\" height=\"100%\" style=\"border: 0px; padding: 0px\">\n\
	<tr>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topleft + "\" width=\""+m_strTabWidthLeft+"\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_top + "\" width=\"100%\" height=\""+m_strTabHeight+"\"></td>\n\
	  <td style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_topright + "\" width=\""+m_strTabWidthRight+"\" height=\""+m_strTabHeight+"\"></td>\n\
	</tr>\n\
	<tr>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_left + "\" height=\"100%\" width=\""+m_strTabWidthLeft+"\"></td>\n\
	  <td height=\"100%\" bgcolor=\"" + /**/ m_strTabBgcolor + "\" style=\"padding: 0px; padding-bottom: 10px\"><span style=\"font-family: "+m_strTabFontname+"; font-size: "+m_strTabFontsize+"; color: "+m_strTabFontcolor+";\"><b>Tab4</b></span></td>\n\
	  <td height=\"100%\" style=\"padding: 0px\"><img src=\"" + /**/ m_fileTab_right + "\" height=\"100%\" width=\""+m_strTabWidthRight+"\"></td>\n\
	</tr> \n\
        </table>\n\
      </td>\n";

	html += "</tr></table>\n</body>\n</html>";
	
	f.WriteString(html);

	f.Close();
	m_pBrowser->bFullRefresh = TRUE;
	m_pBrowser->Navigate("file:\\" + m_strPreview, 0, 0, 0, 0);
	}
	CATCH( CFileException, e )
	{
	#ifdef _DEBUG
      afxDump << "File could not be opened "
              << e->m_cause << "\n";
	#endif
	}
	END_CATCH

	
}

void CTabDlg::OnOK() 
{
	ASSERT(m_pShop);

	if (m_comboTemps.GetCurSel() == 0) { // Keine
		m_pShop->m_fileTab_left.SetFilename("");
		m_pShop->m_fileTab_left_a.SetFilename("");
		m_pShop->m_fileTab_topleft.SetFilename("");
		m_pShop->m_fileTab_topleft_a.SetFilename("");
		m_pShop->m_fileTab_top.SetFilename("");
		m_pShop->m_fileTab_top_a.SetFilename("");
		m_pShop->m_fileTab_topright.SetFilename("");
		m_pShop->m_fileTab_topright_a.SetFilename("");
		m_pShop->m_fileTab_right.SetFilename("");
		m_pShop->m_fileTab_right_a.SetFilename("");
		m_pShop->m_strTabBgcolor = "";
		m_pShop->m_strTabBgcolor_a = "";
		m_pShop->m_strTabFontname = "";
		m_pShop->m_strTabFontname_a = "";
		m_pShop->m_strTabFontsize = "";
		m_pShop->m_strTabFontsize_a = "";
		m_pShop->m_strTabFontcolor = "";
		m_pShop->m_strTabFontcolor_a = "";
		m_pShop->m_strTabCurrentTemplateDir = "";
		m_pShop->m_strTabHeight = "";
		m_pShop->m_strTabWidthLeft = "";
		m_pShop->m_strTabWidthRight = "";
		CDialog::OnOK();
		return;
	}

	if (m_comboTemps.GetCurSel() == 1) { // Aktuelle
		CDialog::OnOK();
		return;
	} 

	if (!m_bFirstTemplate) {
		if (AfxMessageBox("Ihr bisher benutztes Tabdesign wird durch das Template überschrieben!\n\n\
Fortfahren?", MB_YESNO) == IDNO) return;
	}

	CString shopdir = m_pShop->m_Catalog;

	CFileFind ff;
	if (!ff.FindFile(shopdir + "\\tab")) {
		CreateDirectory(shopdir + "\\tab", NULL);
	}

	shopdir = shopdir + "\\tab\\";

	CString curfile = "";

	// Template Files ins Shopverzeichnis kopieren
	curfile = m_fileTab_left;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_left.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_left, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_left_a;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_left_a.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_left_a, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);
	
	curfile = m_fileTab_topleft;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_topleft.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_topleft, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_topleft_a;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_topleft_a.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_topleft_a, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_top;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_top.SetFilename("tab/" + curfile) ;
	CopyFile(m_fileTab_top, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_top_a;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_top_a.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_top_a, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_topright;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_topright.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_topright, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_topright_a;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_topright_a.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_topright_a, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_right;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_right.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_right, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);

	curfile = m_fileTab_right_a;
	curfile = curfile.Right(curfile.GetLength() - curfile.ReverseFind('\\') - 1);
	m_pShop->m_fileTab_right_a.SetFilename("tab/" + curfile);
	CopyFile(m_fileTab_right_a, shopdir + curfile, FALSE);
	SetFileAttributes(shopdir + curfile, FILE_ATTRIBUTE_NORMAL);


	m_pShop->m_strTabBgcolor = m_strTabBgcolor;
	m_pShop->m_strTabBgcolor_a = m_strTabBgcolor_a;
	m_pShop->m_strTabFontname = m_strTabFontname;
	m_pShop->m_strTabFontname_a = m_strTabFontname_a;
	m_pShop->m_strTabFontsize = m_strTabFontsize;
	m_pShop->m_strTabFontsize_a = m_strTabFontsize_a;
	m_pShop->m_strTabFontcolor = m_strTabFontcolor;
	m_pShop->m_strTabFontcolor_a = m_strTabFontcolor_a;

	// Neu 16.10.2003
	m_pShop->m_strTabHeight = 	m_strTabHeight;
	m_pShop->m_strTabWidthLeft = m_strTabWidthLeft;
	m_pShop->m_strTabWidthRight = m_strTabWidthRight;

	m_pShop->m_strTabCurrentTemplateDir = "rel:tab";

	ASSERT(m_pDoc);
	m_pDoc->SetModifiedFlag();
	
	CDialog::OnOK();
}

void CTabDlg::LoadCurTemplate()
{
	ASSERT(m_pShop);

	CString shopdir = m_pShop->m_Catalog;

	m_fileTab_left		= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_left.GetFilename()); 
	m_fileTab_left_a	= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_left_a.GetFilename());
	m_fileTab_topleft	= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_topleft.GetFilename());
	m_fileTab_topleft_a = shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_topleft_a.GetFilename());
	m_fileTab_top		= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_top.GetFilename());
	m_fileTab_top_a		= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_top_a.GetFilename());
	m_fileTab_topright	= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_topright.GetFilename());
	m_fileTab_topright_a= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_topright_a.GetFilename());
	m_fileTab_right		= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_right.GetFilename());
	m_fileTab_right_a	= shopdir + "\\" + ConvSlashesToBackslashes(m_pShop->m_fileTab_right_a.GetFilename());

	m_strTabBgcolor		= m_pShop->m_strTabBgcolor;
	m_strTabBgcolor_a	= m_pShop->m_strTabBgcolor_a;
	m_strTabFontname	= m_pShop->m_strTabFontname;
	m_strTabFontname_a	= m_pShop->m_strTabFontname_a;
	m_strTabFontsize	= m_pShop->m_strTabFontsize;
	m_strTabFontsize_a	= m_pShop->m_strTabFontsize_a;
	m_strTabFontcolor	= m_pShop->m_strTabFontcolor;
	m_strTabFontcolor_a = m_pShop->m_strTabFontcolor_a;
	m_strTabHeight		= m_pShop->m_strTabHeight;
	m_strTabWidthLeft	= m_pShop->m_strTabWidthLeft;
	m_strTabWidthRight	= m_pShop->m_strTabWidthRight;
}

CString CTabDlg::ConvSlashesToBackslashes(CString str)
{
	str.Replace("/", "\\");
	return str;
}

void CTabDlg::DrawMessage(CString message)
{
	CDC* pDC = this->GetDC();
	pDC->DrawText(message, -1, &m_rBrowser, DT_CENTER);
	UpdateWindow();
}

CString CTabDlg::GetFullPath(CString strPath) {
	CString mode = strPath;
	mode.Delete(3, mode.GetLength() - 3);
	if (mode == "abs") {
		return strPath.Right(strPath.GetLength()-4);
	} else if (mode == "rel") {
		return m_pShop->m_Catalog + "\\" + strPath.Right(strPath.GetLength()-4);
	} else { 
		return ""; 
	}
}

void CTabDlg::ShowNoPreview()
{
	// Wenn vorher schon mal ein Preview File angelegt wurde, 
	// dieses jetzt löschen!
	if (!m_strPreview.IsEmpty()) DeleteFile(m_strPreview);

	TRY
	{
		CStdioFile f(m_pShop->m_Catalog + "\\tabtemp.html",
			CFile::modeCreate | CFile::modeWrite | CFile::typeText );

		m_strPreview = m_pShop->m_Catalog + "\\tabtemp.html";
	
		CString html = "";
		
		html = "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01 Transitional//EN\">\n\
<html><head><title>Unbenanntes Dokument</title>\n\
<meta http-equiv=\"Content-Type\" content=\"text/html; charset=iso-8859-1\">\n\
</head><body bgcolor=\"#222222\">\n";	// Head

		html += "<h2 align=\"center\" style=\"font-family: arial; color: #ffffff;\">Bisher keine Tabs verwendet!</h2>\n</body>\n</html>";
	
	f.WriteString(html);

	f.Close();
	m_pBrowser->bFullRefresh = TRUE;
	m_pBrowser->Navigate("file:\\" + m_strPreview, 0, 0, 0, 0);
	}
	CATCH( CFileException, e )
	{
	#ifdef _DEBUG
      afxDump << "File could not be opened "
              << e->m_cause << "\n";
	#endif
	}
	END_CATCH

}

void CTabDlg::OnClose()
{
	delete m_pBrowser;

	CDialog::OnClose();
}