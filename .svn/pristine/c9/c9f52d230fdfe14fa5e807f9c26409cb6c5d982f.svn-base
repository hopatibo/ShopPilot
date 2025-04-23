// HTMLView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
//#include <EXDISP.H>
#include "IstoolDoc.h"
#include "HTMLView.h"
#include "pilotini.h"

// Neu seit: HTMLEditor
#include "ViewTab.h"
#include "ViewTabElem.h"
#include "TabView.h"
#include "MainFrm.h"
// Ende neu

#include "Util.h"
#include ".\htmlview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHTMLView

IMPLEMENT_DYNCREATE(CHTMLView, CHtmlView)

CHTMLView::CHTMLView()
{
	bFullRefresh = FALSE;
	m_sbmd_dlg = new CStaticBuilderMDStatusDlg(this);
	m_sbmd_dlg->Create(IDD_STATICBUILDER_MD_STATUS);
}

CHTMLView::~CHTMLView()
{
	delete m_sbmd_dlg;
}


BEGIN_MESSAGE_MAP(CHTMLView, CHtmlView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_COMMAND(ID_BROWSE_BACK, OnBrowseBack)
	ON_COMMAND(ID_BROWSE_FORWARD, OnBrowseForward)
	ON_UPDATE_COMMAND_UI(ID_BROWSE_FORWARD, OnUpdateBrowseForward)
	ON_UPDATE_COMMAND_UI(ID_BROWSE_BACK, OnUpdateBrowseBack)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	//ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_COMMAND(ID_REFRESH, OnRefresh)
	ON_UPDATE_COMMAND_UI(ID_REFRESH, OnUpdateRefresh)
	ON_WM_LBUTTONUP()
	ON_COMMAND(ID_CHKW3C, OnCheckW3C)
	ON_UPDATE_COMMAND_UI(ID_CHKW3C, OnUpdateCheckW3C)
	ON_WM_PAINT()
	ON_WM_TIMER()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Diagnose CHTMLView

#ifdef _DEBUG
void CHTMLView::AssertValid() const
{
	CHtmlView::AssertValid();
}

void CHTMLView::Dump(CDumpContext& dc) const
{
	CHtmlView::Dump(dc);
}
#endif //_DEBUG



/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHTMLView 




int CHTMLView::OnCreate(LPCREATESTRUCT CS) 
{
	if (CHtmlView::OnCreate(CS) == -1)
	return -1;
	
	if (m_pDocument) 
	{
		((CIstoolDoc*)GetDocument())->m_pHTMLView = this;
	}
	return 0;
}

void CHTMLView::navigate(CString url,CString PostData)
{
	if (!PostData.IsEmpty()) {
		 PostData  = _T(PostData);
		 CByteArray a;
		 for (int i = 0; i < PostData.GetLength(); i++) {
			a.Add(PostData[i]);
		 }
		 TRACE("HTMLView: PostData=%s\n", PostData);
		 Navigate2(url, 0, a, 0, "Content-Type: application/x-www-form-urlencoded\r\n"); 
	}
	else {
		Navigate(url);
	}
}

void CHTMLView::OnInitialUpdate() 
{
	CHtmlView::OnInitialUpdate();
	GetDocument()->OnProjectNotes();
}


void CHTMLView::OnSize(UINT nType, int cx, int cy) 
{
	CHtmlView::OnSize(nType, cx, cy);
	
	// Verkleinern um Tabs noch darstellen zu können
	if (m_wndBrowser.m_hWnd) 
	{
		m_wndBrowser.MoveWindow( 0, 0, cx, cy - 20);
		m_wndBrowser.UpdateWindow();
	}
}


void CHTMLView::OnBrowseBack() 
{
	GoBack();
}

void CHTMLView::OnBrowseForward() 
{
	GoForward();
}



void CHTMLView::OnCommandStateChange(long Command, BOOL Enable)
{
        switch (Command) {
                case CSC_NAVIGATEFORWARD: {
                        m_bForwardEnabled = Enable;
                        break;
                }
                case CSC_NAVIGATEBACK: {
                        m_bBackEnabled = Enable;
                        break;
                }
                case CSC_UPDATECOMMANDS: { 
                        break;
                }
        }
}

void CHTMLView::OnUpdateBrowseForward(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bForwardEnabled);	
}

void CHTMLView::OnUpdateBrowseBack(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bBackEnabled);	
}

void CHTMLView::Print() 
{
	CHtmlView::OnFilePrint();
}

void CHTMLView::OnRefresh() 
{
	// Refresh entspricht nun einem Refresh per Strg+F5
	Refresh2(REFRESH_COMPLETELY);
}

void CHTMLView::OnUpdateRefresh(CCmdUI* pCmdUI) 
{
}

// Neu seit: HTMLEditor
CIstoolDoc* CHTMLView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}

void CHTMLView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	int i = pMFRAME->m_rViewTab.HitTest(point);
	//done TODO: switchviews
	CHtmlView::OnLButtonUp(nFlags, point);
	SetFocus();
	if (i != 0) pMFRAME->SwitchViews(i);
}
// Ende neu

void CHTMLView::OnNavigateComplete2(LPCTSTR strURL)
{
	// Wenn Flag gesetzt -> EINmal vollständigen Refresh durchführen
	if (bFullRefresh) {
		Refresh2(REFRESH_COMPLETELY);
		bFullRefresh = FALSE;
	}

	CHtmlView::OnNavigateComplete2(strURL);
}

void CHTMLView::OnDocumentComplete(LPCTSTR lpszURL)
{
	if (m_stack.GetCount()) {
		//AfxMessageBox("Nav Complete");
		TRACE("--- Nav Complete --- Todo: %d\n", m_stack.GetCount());
		this->SetTimer(1, 60000, 0);
	}

	if (m_sbmd_dlg->IsWindowVisible()) {
		m_sbmd_dlg->setUrlDone(lpszURL);
		if (!m_stack.GetCount()) { m_sbmd_dlg->hide(); }
	}

	CHtmlView::OnDocumentComplete(lpszURL);
}

void CHTMLView::stack_process_start(BOOL bShowStatusDlg) {
	if (m_stack.GetCount()) {
		if (bShowStatusDlg) {
			m_sbmd_dlg->setUrls(m_stack);
			m_sbmd_dlg->show(this);
		}
		stack_process();
	}
}

void CHTMLView::stack_process() {
	//TRACE("--- Processing Stack --- Count: %d\n", m_stack.GetCount());
	if (m_stack.GetCount()) {
		CString url = m_stack.RemoveHead();
		m_sbmd_dlg->setUrlActive(url);
		//TRACE("\t-> %s\n", url);
		navigate(url);
	}
}

void CHTMLView::stack_set(CStringList& urls) {
	stack_reset();
	POSITION pos = urls.GetHeadPosition();
	while (pos) {
		m_stack.AddTail(urls.GetAt(pos));
		urls.GetNext(pos);
	}
}

void CHTMLView::stack_push(CString url) {
	m_stack.AddTail(url);
}

CString CHTMLView::stack_pop() {
	if (!m_stack.GetCount()) return "";
	return m_stack.RemoveHead();
}

void CHTMLView::stack_reset() {
	m_stack.RemoveAll();
	KillTimer(1);
}

int CHTMLView::stack_getcount() {
	return m_stack.GetCount();
}

void CHTMLView::OnTimer(UINT nIDEvent)
{
	//TRACE("--- OnTimer --- \n");
	if (nIDEvent == 1) {
		KillTimer(1);
		stack_process();
	}

	CHtmlView::OnTimer(nIDEvent);
}

void CHTMLView::OnPaint()
{
	CPaintDC dc(this);
	if (m_wndBrowser.m_hWnd)
		pMFRAME->m_rViewTab.Draw(GetDC());
}

void CHTMLView::OnBeforeNavigate2(LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName, CByteArray& baPostedData, LPCTSTR lpszHeaders, BOOL* pbCancel)
{
	CString strURL = CString(lpszURL);
	strURL.Replace("/", "\\");
	int iPos = strURL.ReverseFind('\\');
	if (iPos > -1) {
		CString strName = strURL.Right(strURL.GetLength() - iPos - 1);
		iPos = strName.ReverseFind('.');
		if (iPos > -1) {
			CString strExt = strName.Right(strName.GetLength() - iPos - 1);
			if (strExt.CompareNoCase("ist") == 0) {
				//AfxMessageBox("openening " + strName);
				*pbCancel = TRUE;
				AfxGetApp()->OpenDocumentFile(lpszURL);
			}
		}
	}
	if (!*pbCancel) 
		CHtmlView::OnBeforeNavigate2(lpszURL, nFlags, lpszTargetFrameName, baPostedData, lpszHeaders, pbCancel);
}

void CHTMLView::OnCheckW3C() 
{
	CString strHTML = "";
	if (GetSource(strHTML)) {
		CWaitCursor wc;
		// Da GetSource leider einen kaputten String (am Stringende noch nicht-existente Sonderzeichen angehangen) zurückgibt,
		// muss das Auslesen des Quellcodes wie in diesem Block erfolgen.
		{
			strHTML = "";

			CString * str = NULL;
			IStream *pStream = NULL;
			IDispatch *pDisp = NULL;
			IPersistStreamInit *pPersist = NULL;

			if (SUCCEEDED(CreateStreamOnHGlobal(NULL, TRUE, &pStream)) &&
			(pDisp = GetHtmlDocument()) &&
			(SUCCEEDED(pDisp->QueryInterface(IID_IPersistStreamInit, (void **)&pPersist))))
			{
			str = new CString();
			pPersist->Save(pStream, FALSE);

			LARGE_INTEGER li;
			li.QuadPart = 0L;
			pStream->Seek(li, STREAM_SEEK_SET, NULL);

			STATSTG stat;
			pStream->Stat(&stat, 0);

			char *pChar = str->GetBuffer(stat.cbSize.LowPart + 1);
			DWORD dwRead;
			pStream->Read(pChar, stat.cbSize.LowPart, &dwRead);

			pChar[dwRead] = '\0';
			str->ReleaseBuffer();
			}

			// clean up
			if (pPersist)
			pPersist->Release();

			if (pDisp)
			pDisp->Release();

			if (pStream)
			pStream->Release();

			strHTML = *str;
		}

		CString postdata = "";

		// Die POST-Daten MÜSSEN durch \r\n getrennt sein und nicht nur \n
		strHTML.Replace("\r", "");
		strHTML.Replace("\n", "\r\n");

		// Multipart-POST erzeugen
		postdata = "-----------------------------7d86914140e\r\nContent-Disposition: form-data; name=\"fragment\"\r\n\r\n";
		postdata += strHTML + "\r\n-----------------------------7d86914140e--\r\n";
		CString strHeaders = "Content-Type: multipart/form-data; boundary=---------------------------7d86914140e";

		// String nach UTF8 kodieren
		wchar_t buf[200000];
		char bufutf8[200000];
		int len1 = MultiByteToWideChar(CP_ACP, 0, postdata, postdata.GetLength(), buf, 200000);
		int len2 = WideCharToMultiByte(CP_UTF8,0, buf, len1, bufutf8, 200000, NULL, 0);

		// POST abschicken
		CInternetSession session;
		CHttpConnection* pConnection =
			session.GetHttpConnection(_T("validator.w3.org"), (INTERNET_PORT)80, NULL, NULL);
		CHttpFile* pFile =
			pConnection->OpenRequest(CHttpConnection::HTTP_VERB_POST,
			_T("check"));
		BOOL result = pFile->SendRequest(strHeaders, (LPVOID)bufutf8, len2);
		
		DWORD dwRet;
		pFile->QueryInfoStatusCode(dwRet);
		CString strResult = "";

		if (dwRet != HTTP_STATUS_OK) {
			int i = 0;
		} else {
			CString tempfile = CUtil::GetSystemTempDir();
			tempfile += "\\_w3c.html";

			CStdioFile file;
			file.Open(tempfile, CFile::modeCreate | CFile::modeWrite);
			
			TCHAR sz[1024];
			while (pFile->ReadString(sz, 1023))
			{
				strResult += (CString) sz;
			}

			strResult.Replace("<head>", "<head><base href=\"http://validator.w3.org\">");

			file.WriteString(strResult);
			file.Close();
			bFullRefresh = TRUE;
			navigate(tempfile);
		}
	} else {
		//AfxMessageBox("err");
	}
}

void CHTMLView::OnUpdateCheckW3C(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}
