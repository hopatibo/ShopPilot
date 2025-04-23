// DBStatusDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "DBStatusDlg.h"
#include ".\dbstatusdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDBStatusDlg 

CDBStatusDlg::CDBStatusDlg()
{
    CommonConstruct();
}

CDBStatusDlg::CDBStatusDlg(CWnd* pParent, LPCTSTR pszTitle, BOOL bSmooth /* = FALSE */)
{
    CommonConstruct();
    m_strTitle = pszTitle;
    Create(pParent, pszTitle, bSmooth);
}

void CDBStatusDlg::CommonConstruct()
{
    m_nNumTextLines  = 4;
    m_nPrevPos       = 0;
    m_nPrevPercent   = 0;
    m_nStep          = 1;
    m_nMinValue      = 0;
    m_nMaxValue      = 100;

    m_strTitle       = _T("Progress");
    m_strCancelLabel = _T(" Cancel ");
    m_cancel	     = FALSE;
    m_bModal         = FALSE;
	m_nPrintedLines	 = 0;

    m_bPersistantPosition = TRUE;   // saves and restores position automatically
}

CDBStatusDlg::~CDBStatusDlg()
{
    DestroyWindow();
}

BOOL CDBStatusDlg::Create(CWnd* pParent, LPCTSTR pszTitle, BOOL bSmooth /* = FALSE */)
{
    BOOL bSuccess;

    // Register window class
    CString csClassName = AfxRegisterWndClass(CS_OWNDC|CS_HREDRAW|CS_VREDRAW,
                                              ::LoadCursor(NULL, IDC_ARROW),
                                              CBrush(::GetSysColor(COLOR_BTNFACE)));

    // Get the system window message font for use in the cancel button and text area
    m_ncm.cbSize = sizeof(NONCLIENTMETRICS);
    VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &m_ncm, 0));
    m_font.CreateFontIndirect(&(m_ncm.lfMessageFont)); 

    // If no parent supplied then try and get a pointer to it anyway
    if (!pParent) pParent = AfxGetMainWnd();

    // Create popup window
    bSuccess = CreateEx(WS_EX_DLGMODALFRAME, // Extended style
                        csClassName,                       // Classname
                        pszTitle,                          // Title
                        WS_OVERLAPPEDWINDOW|WS_BORDER,     // style
                        0,0,                               // position - updated soon.
                        550,400,	                       // Size - updated soon
                        pParent->GetSafeHwnd(),            // handle to parent
                        0,                                 // No menu
                        NULL);    
    if (!bSuccess) return FALSE;

    // Now create the controls
    CRect TempRect(0,0,100,100);

    bSuccess = m_ctrlInfo.Create(WS_CHILD|WS_VISIBLE|WS_BORDER|SS_NOPREFIX|SS_LEFTNOWORDWRAP
				|ES_READONLY|ES_NOHIDESEL|ES_MULTILINE|ES_AUTOVSCROLL|
				WS_HSCROLL|WS_VSCROLL & ~ES_UPPERCASE,
                             TempRect, this, IDC_INFO);
    if (!bSuccess) return FALSE;

    DWORD dwProgressStyle = WS_CHILD|WS_VISIBLE;
#ifdef PBS_SMOOTH    
    if (bSmooth)
       dwProgressStyle |= PBS_SMOOTH;
#endif
    bSuccess = m_wndProgress.Create(dwProgressStyle, TempRect, this, IDC_DBSD_PROGRESS);
    if (!bSuccess) return FALSE;

    bSuccess = m_CancelButton.Create(_T("Abbrechen"), 
                                     WS_CHILD|WS_VISIBLE|WS_TABSTOP| BS_PUSHBUTTON, 
                                     TempRect, this, IDC_DBSD_CANCEL);
	if (!bSuccess) return FALSE;


    bSuccess = m_WeiterButton.Create("Weiter->", 
                                     WS_CHILD|WS_VISIBLE|WS_TABSTOP| BS_PUSHBUTTON, 
                                     TempRect, this, IDC_DBSD_WEITER);
	if (!bSuccess) return FALSE;


    bSuccess = m_WiederhButton.Create("Wiederholen", 
                                     WS_CHILD|WS_VISIBLE|WS_TABSTOP| BS_PUSHBUTTON, 
                                     TempRect, this, IDC_DBSD_WIEDERH);
	if (!bSuccess) return FALSE;


    bSuccess = m_ClearButton.Create("Anzeige löschen", 
	                                    WS_CHILD|WS_VISIBLE|WS_TABSTOP| BS_PUSHBUTTON, 
                                     TempRect, this, IDC_DBSD_CLEAR);
	if (!bSuccess) return FALSE;
	// MessageBox("S1");
	
	m_CancelButton.SetFont(&m_font, TRUE);
	m_WeiterButton.SetFont(&m_font, TRUE);
	m_ClearButton.SetFont(&m_font, TRUE);
	m_WiederhButton.SetFont(&m_font, TRUE);
    m_ctrlInfo.SetFont(&m_font, TRUE);
	// MessageBox("S2");


//IDD_DB_STATUS_DLG DIALOG DISCARDABLE  0, 0, 259, 183
//STYLE DS_MODALFRAME | WS_POPUP | WS_CAPTION | WS_SYSMENU
//CAPTION "Datenbank replizieren"
//FONT 8, "MS Sans Serif"
//BEGIN
//    DEFPUSHBUTTON   "Weiter ->",IDOK,202,162,50,14
//    PUSHBUTTON      "Abbrechen",IDCANCEL,147,162,50,14
//    PUSHBUTTON      "Wiederholen",IDC_SCRIPT,7,162,58,14
//    PUSHBUTTON      "Anzeige löschen",IDC_CLEAR,71,162,58,14
//    EDITTEXT        IDC_INFO,7,7,245,125,ES_MULTILINE | ES_AUTOVSCROLL | 
//                    ES_NOHIDESEL | ES_WANTRETURN | WS_VSCROLL
//    CONTROL         "Progress1",IDC_PROGRESS1,"msctls_progress32",WS_BORDER,
//                    7,140,245,10
//END

	// Now reposition the controls...

    m_CancelButton.MoveWindow(2*104,2*142,2*40,2*11);
    m_WeiterButton.MoveWindow(2*150,2*142,2*40,2*11); 
    m_WiederhButton.MoveWindow(2*7,2*142,2*44,2*11);
    m_ClearButton.MoveWindow(2*55,2*142,2*44,2*11);

	m_ctrlInfo.MoveWindow(2*7,2*7,2*180,2*110);	
    m_wndProgress.MoveWindow(2*7,2*130,2*180,2*6);
	// MessageBox("S3");

    // Center and show window
    CenterWindow();
    Show();
	// MessageBox("S4");
    return TRUE;
}

BOOL CDBStatusDlg::GoModal(LPCTSTR pszTitle /*=_T("Progress")"*/, BOOL bSmooth /*=FALSE*/)
{
    CWnd *pMainWnd = AfxGetMainWnd();

    if (!::IsWindow(m_hWnd) && !Create(pMainWnd, pszTitle, bSmooth))
        return FALSE;

    // Disable main window
    if (pMainWnd)
        pMainWnd->EnableWindow(FALSE);

    // Re-enable this window
    EnableWindow(TRUE);

    m_bModal = TRUE;

    return TRUE;
}
    
void CDBStatusDlg::SetWindowSize(int nNumTextLines, int nWindowWidth /*=390*/)
{
}

void CDBStatusDlg::OnClear() 
{ 
    if (!::IsWindow(GetSafeHwnd()))
		return;
	m_ctrlInfo.SetWindowText("");
	UpdateWindow();
}

void CDBStatusDlg::Hide()  
{ 
    if (!::IsWindow(GetSafeHwnd())) 
        return;

    if (IsWindowVisible())
    {
        ShowWindow(SW_HIDE);
        ModifyStyle(WS_VISIBLE, 0);
    }
}

void CDBStatusDlg::Show()  
{ 
    if (!::IsWindow(GetSafeHwnd()))
        return;

    if (!IsWindowVisible())
    {
        ModifyStyle(0, WS_VISIBLE);
        ShowWindow(SW_SHOWNA);
		// MessageBox("S5");
        RedrawWindow(NULL,NULL,RDW_ERASE|RDW_FRAME|RDW_INVALIDATE);
		// MessageBox("S6");
    }
}

void CDBStatusDlg::SetRange(int nLower, int nUpper, int nStep /* = 1 */)    
{
    if (!::IsWindow(GetSafeHwnd())) 
        return;

    m_wndProgress.SetRange32(nLower, nUpper);

    m_nMaxValue = nUpper;
    m_nMinValue = nLower;
    m_nStep     = nStep;

    m_wndProgress.SetStep(nStep);
}

int CDBStatusDlg::OffsetPos(int nPos)
{ 
    if (!::IsWindow(GetSafeHwnd())) 
        return m_nPrevPos;

    Show();

    return SetPos(m_nPrevPos + nPos);  
}

int CDBStatusDlg::StepIt()                
{
    if (!::IsWindow(GetSafeHwnd())) 
        return m_nPrevPos;

    Show();

    return SetPos(m_nPrevPos + m_nStep); 
}

int CDBStatusDlg::SetStep(int nStep)
{
    int nOldStep = m_nStep;
    m_nStep = nStep;
    if (!::IsWindow(GetSafeHwnd())) 
        return nOldStep;

    return m_wndProgress.SetStep(nStep); 
}

int CDBStatusDlg::SetPos(int nPos)                    
{
    ASSERT(-0x7FFFFFFF <= nPos && nPos <= 0x7FFFFFFF);

    if (!::IsWindow(GetSafeHwnd())) 
        return m_nPrevPos;

    Show();
    CString strTitle;
    int nPercentage;
    
    m_nPrevPos = nPos;

    if (m_nMaxValue > m_nMinValue)
        nPercentage = (nPos*100)/(m_nMaxValue - m_nMinValue);
    else
        nPercentage = 0;

    if (nPercentage != m_nPrevPercent) 
    {
        m_nPrevPercent = nPercentage;
        strTitle.Format(_T("%s [%d%%]"),m_strTitle,nPercentage);
        SetWindowText(strTitle);
    }
	//TRACE("%d|%d|%d\n", nPos, m_nMaxValue, nPercentage);
    return m_wndProgress.SetPos(nPos);        
}


BEGIN_MESSAGE_MAP(CDBStatusDlg, CWnd)
    //{{AFX_MSG_MAP(CDBStatusDlg)
    ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
    ON_BN_CLICKED(IDC_DBSD_CANCEL, OnCancel)
    ON_BN_CLICKED(IDC_DBSD_WEITER, OnWeiter)
    ON_BN_CLICKED(IDC_DBSD_WIEDERH, OnWiederholen)
    ON_BN_CLICKED(IDC_DBSD_CLEAR, OnClear)
	ON_WM_SIZE()
	ON_COMMAND(IDC_DBSD_COPY, OnCopy)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDBStatusDlg message handlers

BOOL CDBStatusDlg::OnEraseBkgnd(CDC* pDC) 
{
    // Fill background with Catchment background colour
    CBrush backBrush(GetSysColor(COLOR_BTNFACE));
    CBrush* pOldBrush = pDC->SelectObject(&backBrush);
    CRect rect;
    pDC->GetClipBox(&rect);     // Erase the area needed
    pDC->PatBlt(rect.left, rect.top, rect.Width(), rect.Height(), PATCOPY);
    pDC->SelectObject(pOldBrush);

    return TRUE;
}

void CDBStatusDlg::OnCancel() 
{
    m_cancel = TRUE;
}

void CDBStatusDlg::OnWiederholen() 
{
    m_bwiederholen = TRUE;
}

void CDBStatusDlg::OnWeiter() 
{
    m_bweiter = TRUE;
    Hide();

    if (m_bModal)
        SendMessage(WM_CLOSE);

    CWnd *pWnd = AfxGetMainWnd();
    if (pWnd && ::IsWindow(pWnd->m_hWnd))
        pWnd->SetForegroundWindow();
}


BOOL CDBStatusDlg::DestroyWindow() 
{
    if (m_bModal)
    {
        m_bModal = FALSE;
        CWnd *pMainWnd = AfxGetMainWnd();

        if (pMainWnd)
            pMainWnd->EnableWindow(TRUE);
    }
	
	return CWnd::DestroyWindow();
}

// Wird vom Kontextmenü aufgerufen
void CDBStatusDlg::OnCopy() 
{
	m_ctrlInfo.Copy();
}

// Message pumping function that can either be used to pump messages during
// long operations. This version will only pass messages to this window (and
// all child windows). (Thanks to Michael <mbh-ep@post5.tele.dk> for this)
void CDBStatusDlg::PeekAndPump(BOOL bCancelOnESCkey /*= TRUE*/)
{
    if (m_bModal && ::GetFocus() != m_hWnd)
        SetFocus();

    MSG msg;
    while (!m_bweiter && ::PeekMessage(&msg, NULL,0,0,PM_NOREMOVE)) 
    {
		// Copy per Strg+C abfangen
		if (msg.message == WM_KEYDOWN)
		{
			if ((msg.wParam == 'c') || (msg.wParam == 'C'))
			{
				short s = ::GetAsyncKeyState(VK_CONTROL);
				if (s != 0) {
					m_ctrlInfo.Copy();
				}
			}
		}
		// Kontextmenü darstellen
		if (msg.message == WM_RBUTTONUP) {
			CPoint test = (CPoint)msg.pt;
			CRect rect;
			m_ctrlInfo.GetWindowRect(&rect);
			if (rect.PtInRect(test))
			{
				// Menü erstellen
				CMenu contextMenu;
				CMenu popMenu;
				VERIFY(contextMenu.CreateMenu());
				VERIFY(popMenu.CreatePopupMenu());
				popMenu.AppendMenu(MF_STRING, IDC_DBSD_COPY, (LPCSTR)"Kopieren");
				contextMenu.AppendMenu(MF_POPUP, (UINT) popMenu.m_hMenu, "Kontext");

				// Anzeigen
 				contextMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,test.x, test.y,this);
			}
			
		}
		if (!AfxGetApp()->PumpMessage()) 
        {
            ::PostQuitMessage(0);
            return;
        } 
    }
}

void CDBStatusDlg::Display(CString s, BOOL bBold, BOOL bUnderline, BOOL bItalic, COLORREF rgbColor)
{
	m_nPrintedLines++;
	s += "\r\n";
	m_ctrlInfo.SetSel(m_ctrlInfo.GetTextLengthEx(GTL_USECRLF), m_ctrlInfo.GetTextLengthEx(GTL_USECRLF));
	if (bBold || bUnderline || bItalic || (rgbColor != RGB(0,0,0)))
	{
		CHARFORMAT2 cf;
		cf.dwMask = 0;
		cf.dwEffects = 0;
		if (bBold)
		{
			cf.dwMask |= CFM_BOLD;
			cf.dwEffects |= CFE_BOLD;
		}
		if (bItalic)
		{
			cf.dwMask |= CFM_ITALIC;
			cf.dwEffects |= CFE_ITALIC;
		}
		if (bUnderline)
		{	
			cf.dwMask |= CFM_UNDERLINE;
			cf.dwEffects |= CFE_UNDERLINE;
		}
		if (rgbColor != RGB(0,0,0))
		{	
			cf.dwMask |= CFM_COLOR;
            cf.crTextColor = rgbColor;
		}
		m_ctrlInfo.SetSelectionCharFormat(cf);
	}
	// Text einfügen
	m_ctrlInfo.ReplaceSel(s);
	// Cursor ans Ende setzen
	m_ctrlInfo.SetSel(m_ctrlInfo.GetTextLengthEx(GTL_USECRLF), m_ctrlInfo.GetTextLengthEx(GTL_USECRLF));


	/*m_Info.SetSel(-1,1);
	m_Info.ReplaceSel(s + "\r\n");
	UpdateWindow();*/
}


void CDBStatusDlg::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	if (!this->m_hWnd) return;

	CRect rect;
	GetWindowRect(&rect);
	
	CRect btn;
	CRect rnew;

	m_WeiterButton.GetWindowRect(&btn);
	rnew = CRect(cx - btn.Width() - 10, cy - btn.Height() - 10, cx - 10, cy - 10);
    m_WeiterButton.MoveWindow(&rnew);
	rnew = CRect(cx - 2*(btn.Width()+10), cy - btn.Height() - 10, cx - 1*(btn.Width()+10), cy - 10);
	m_CancelButton.MoveWindow(&rnew);
	rnew = CRect(cx - 3*(btn.Width()+10), cy - btn.Height() - 10, cx - 2*(btn.Width()+10), cy - 10);
	m_ClearButton.MoveWindow(&rnew);
	rnew = CRect(cx - 4*(btn.Width()+10), cy - btn.Height() - 10, cx - 3*(btn.Width()+10), cy - 10);
    m_WiederhButton.MoveWindow(&rnew);

	rnew = CRect(10, cy - btn.Height() - 10 - 25, cx - 10, cy - btn.Height() - 15);
	m_wndProgress.MoveWindow(&rnew);
	

	rnew = CRect(10, 10, cx - 10, cy - btn.Height() - 40);
	m_ctrlInfo.MoveWindow(&rnew);
}
void CDBStatusDlg::OnClose()
{
	// Wenn die Standardbehandlung für Close bleiben würde,
	// würde sich das Programm (zumindest in der DEBUG) 
	// beim Beenden aufhängen...
	OnCancel();
}
