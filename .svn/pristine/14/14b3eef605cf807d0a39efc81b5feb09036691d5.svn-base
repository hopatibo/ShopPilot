// DiagrammView.cpp : Implementierung der Klasse CDiagrammView
//

#include "stdafx.h"

#include <afxtempl.h>

#include "VFView.h"
#include "VFSeite.h"
#include "VFText.h"
#include "inputbox.h"
#include "../SeiteFormularSheet.h"
#include "../resource.h"
#include "VFLib.h"
#include "../seitesheet.h"

#include "vmemdc.h"

#include "../catobj.h"
#include "../tabview.h"
#include "../PageDlg.h"

#ifndef __ISTOOLDOC__
#define __ISTOOLDOC__
#include "../istooldoc.h"
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CVFView

IMPLEMENT_DYNCREATE(CVFView, CScrollView)

BEGIN_MESSAGE_MAP(CVFView, CScrollView)
	//{{AFX_MSG_MAP(CVFView)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDT_NEUEINFOSEITE, OnNeueInfoSeite)
	ON_BN_CLICKED(IDT_NEUEFORMSEITE, OnNeueFormSeite)
	ON_COMMAND(IDM_SEITELOESCHEN, OnSeiteloeschen)
	ON_UPDATE_COMMAND_UI(IDM_SEITELOESCHEN, OnUpdateSeiteloeschen)
	ON_COMMAND(IDM_LINIEBEGRADIGEN, OnLiniebegradigen)
	ON_UPDATE_COMMAND_UI(IDM_LINIEBEGRADIGEN, OnUpdateLiniebegradigen)
	ON_COMMAND(IDM_LINIELOESCHEN, OnLinieloeschen)
	ON_UPDATE_COMMAND_UI(IDM_LINIELOESCHEN, OnUpdateLinieloeschen)
	ON_COMMAND(IDM_CONNNEG, OnConnneg)
	ON_UPDATE_COMMAND_UI(IDM_CONNNEG, OnUpdateConnneg)
	ON_COMMAND(IDM_CONNPOS, OnConnpos)
	ON_UPDATE_COMMAND_UI(IDM_CONNPOS, OnUpdateConnpos)
	ON_WM_TIMER()
	ON_WM_ERASEBKGND()
	ON_COMMAND(IDM_EIGENSCHAFTEN, OnSeiteEigenschaften)
	ON_UPDATE_COMMAND_UI(IDM_EIGENSCHAFTEN, OnUpdateSeiteEigenschaften)
	ON_BN_CLICKED(IDT_TEXT, OnNeuerText)

	ON_COMMAND(IDM_TEXTEIGENSCHAFTEN, OnTextEigenschaften)
	ON_COMMAND(IDM_TEXTLOESCHEN, OnTextLoeschen)
	//}}AFX_MSG_MAP
	// Standard-Druckbefehle
	ON_COMMAND(ID_FILE_PRINT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CScrollView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVFView Konstruktion/Destruktion
CVFView::CVFView()
{
	// Cursor laden
	m_MouseCursor_Normal = (AfxGetApp()->LoadStandardCursor(IDC_ARROW));
	m_MouseCursor_Linie = (AfxGetApp()->LoadStandardCursor(IDC_NO));
	m_MouseCursor_LinieOK = (AfxGetApp()->LoadCursor(IDC_CURLINIE));
	m_MouseCursor_Versch = (AfxGetApp()->LoadStandardCursor(IDC_SIZEALL));
	m_MouseCursor_Seite = (AfxGetApp()->LoadCursor(IDC_CURSEITE));
	m_MouseCursor_Text = (AfxGetApp()->LoadCursor(IDC_CURTEXT));
	m_MouseCursor_TextResize = (AfxGetApp()->LoadStandardCursor(IDC_SIZENWSE));   

	m_pIstoolDoc = NULL;
	Eingefangen = FALSE;
	m_pSeiten = NULL;
	m_pLines = NULL;
	m_pTexts = NULL;
	m_aktModus = MODUS_NORMAL;
	m_pSelectedObj = NULL;
	m_pPages = NULL;
	m_pForms = NULL;
	m_LastPoint = CPoint (-1,-1);
	m_LastPointPaint = CPoint (-1,-1);
	m_pPage1 = NULL;
	
}

CVFView::~CVFView()
{
	if (m_pSeiten) {
		while (m_pSeiten->GetCount()) delete m_pSeiten->RemoveHead();
	}
	if (m_pLines) {
		while (m_pLines->GetCount()) delete m_pLines->RemoveHead();
	}
	if (m_pTexts) {
		while (m_pTexts->GetCount()) delete m_pTexts->RemoveHead();
	}
}

BOOL CVFView::PreCreateWindow(CREATESTRUCT& cs)
{
	return CScrollView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CVFView Zeichnen

void CVFView::OnDraw(CDC* pDC)
{
	// Zuordnungen neu laden
	this->ReloadAll();
	
	POSITION pos;
	
	// Seite in Liste aller Seiten / Linien nach oben bringen
	// --> damit sie bei Verschiebung nicht unter eine
	//	   andere "rutscht"
	if (m_pSelectedObj != NULL) {
		if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) {
			pos = m_pSeiten->Find((CVFSeite*)m_pSelectedObj, NULL);
			if (pos == NULL) {
				m_pSelectedObj = NULL;
			} else {
				m_pSeiten->RemoveAt(pos);
				m_pSeiten->AddTail((CVFSeite*)m_pSelectedObj);
			}
		} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine))) {
			pos = m_pLines->Find((CVFLine*)m_pSelectedObj, NULL);
			if (pos == NULL) {
				m_pSelectedObj = NULL;
			} else {
				m_pLines->RemoveAt(pos);
				m_pLines->AddTail((CVFLine*)m_pSelectedObj);
			}
		}
	}

	CPoint point;
	CClientDC dc(this);
	OnPrepareDC(&dc);

	CVFLine* line;
	CVFSeite *pSeite;
	CVMemDC memDC(pDC);

	// Zeichnen aller Linien
	pos = m_pLines->GetHeadPosition();
	while (pos != NULL) {
		line = (CVFLine*) m_pLines->GetAt(pos);	
		line->Zeichne(memDC, FALSE, 0);
		m_pLines->GetNext(pos);
	}	
		
	// Zeichnen aller Seiten
	pos = m_pSeiten->GetHeadPosition();
	while (pos != NULL) {
		pSeite = m_pSeiten->GetAt(pos);
		pSeite->Zeichne(memDC, memDC, FALSE, 0);
		m_pSeiten->GetNext(pos);
	}	

	CVFText* ptext;
	// Zeichnen der Texte
	pos = m_pTexts->GetHeadPosition();
	while (pos != NULL) {
		ptext = m_pTexts->GetAt(pos);
		ptext->Zeichne(memDC, memDC, FALSE, 0);
		m_pTexts->GetNext(pos);
	}	
}

void CVFView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();
	
	CSize sizeTotal;
	
	sizeTotal.cx = sizeTotal.cy = 900;
	SetScrollSizes(MM_TEXT, sizeTotal);
}

/////////////////////////////////////////////////////////////////////////////
// CVFView Drucken

BOOL CVFView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// Standardvorbereitung
	return DoPreparePrinting(pInfo);
}

/////////////////////////////////////////////////////////////////////////////
// CVFView Diagnose

#ifdef _DEBUG
void CVFView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CVFView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CVFView Nachrichten-Handler

void CVFView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CRect ClientRect;
	GetClientRect(ClientRect);

	// MODUS: FORMULAR / INFOSEITE*********************************************
	//        ANLEGEN
	if (m_aktModus == MODUS_INFOSEITE || m_aktModus == MODUS_FORMULAR) {
		CVFSeite *pseite;		// Neue Seite
		CPage* pnewpage;		// Pointer auf die von SP angelegte neue CPage

		// Es werden die Funktionen von SP (CTabView) benutzt
		if (m_aktModus == MODUS_INFOSEITE) {
			SetToNormalModus();
			pnewpage = m_pIstoolDoc->m_pTabView->TreeNeuInfoSeite();
			if (pnewpage == NULL) return;	// Abbrechen gedrückt
			pseite = new CVFSeite(CPage::PT_INFO);
		} else if (m_aktModus == MODUS_FORMULAR) {
			SetToNormalModus();
			pnewpage = m_pIstoolDoc->m_pTabView->TreeNeuFormular();
			if (pnewpage == NULL) return;	// Abbrechen gedrückt
			pseite = new CVFSeite(CPage::PT_FORM);
		}
		point += GetDeviceScrollPosition();
		pseite->SetMiddlePoint(point);
		pseite->SetPage(pnewpage);
		m_pSeiten->AddTail(pseite);
		m_pIstoolDoc->SetModifiedFlag(TRUE);
		UpdateSelektion(&point);
		return;
	} else 
	// MODUS: TEXTFELD *********************************************
	//        ANLEGEN
	if (m_aktModus == MODUS_TEXT) {
		CVFText* ptext = new CVFText;
		CRect rect = CRect(point.x, point.y, point.x + 30, point.y + 30);
		ptext->SetRect(rect);
		CVFInputBox ib(NULL, "Text:");
		if (ib.DoModal() == IDOK) {
			CString text = ib.m_Eingabe;
			ptext->SetText(text);
			m_pTexts->AddTail(ptext);
			m_pIstoolDoc->SetModifiedFlag(TRUE);
		} else {
			delete ptext;
		}
		SetToNormalModus();
		Invalidate(TRUE);
	}

	CObject* pObj = m_pSelectedObj;
	int selstatus = UpdateSelektion(&point);

	// Fehlerbehandlung wenn vorher verbinden ausgewählt wurde!
	if (m_pSelectedObj == NULL && (m_aktModus == MODUS_LINIEPOS || m_aktModus == MODUS_LINIENEG)) {
		m_pSelectedObj = pObj;
		SetAllUnselected(m_pSelectedObj);
		return;
	} else if (m_pSelectedObj == NULL) return;	// Nix markiert?		

	// MODUS: LINIE ***********************************************************
	//        (VERBINDEN)
	if (m_aktModus == MODUS_LINIEPOS) { 
		if (!m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) return; /////////////////////////
		ASSERT(m_pPage1 != NULL);
		CFormObj* pf = CVFLib::FindFormByIdNr(
			m_pPage1->GetIntIdNr(), m_pForms);
		ASSERT (pf != NULL);
		pf->SetNextPage(((CVFSeite*)m_pSelectedObj)->GetPage()->GetIdNr());
		SetToNormalModus();
		m_pIstoolDoc->SetModifiedFlag(TRUE);
		Invalidate(TRUE);
	} else if (m_aktModus == MODUS_LINIENEG) {
		if (!m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) return; /////////////////////////
		ASSERT(m_pPage1 != NULL);
		CFormObj* nf = CVFLib::FindFormByIdNr(
			m_pPage1->GetIntIdNr()+1, m_pForms);
		ASSERT (nf != NULL);
		nf->SetNextPage(((CVFSeite*)m_pSelectedObj)->GetPage()->GetIdNr());
		SetToNormalModus();
		m_pIstoolDoc->SetModifiedFlag(TRUE);
		Invalidate(TRUE);
	}
	// MODUS: NORMAL **********************************************************
	if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) {
		if (selstatus != 1) return;	// Nur erstmalig angeklickt
		// Benutzer will Seite verschieben
		SetCapture();
		Eingefangen = TRUE;
		MausPos = point;
		m_LastPointPaint = point;
		::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
		m_pIstoolDoc->SetModifiedFlag(TRUE);	
		return;
	}
	if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) {
		if (selstatus != 1) return;	// Nur erstmalig angeklickt
		// Benutzer will Seite verschieben / Vergrössern
		SetCapture();
		Eingefangen = TRUE;
		MausPos = point;
		m_LastPointPaint = point;
		if (m_aktModus == MODUS_TEXTRESIZE) {
			::SetCursor(m_MouseCursor_TextResize);
		} else {
			::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
		}
		m_pIstoolDoc->SetModifiedFlag(TRUE);	
		return;
	}
	if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine))) {
		if (selstatus != 1) return;	// Nur erstmalig angeklickt

		CVFLine *pline = (CVFLine*) m_pSelectedObj;

		// Benutzer hat Punkt einer Linie angeklickt
		if (pline->ClickedPoint(point) != NULL) {
			SetCapture();
			MausPos = point;
			// Mit diesem Punkt wird gearbeitet
			m_pCurPoint = pline->ClickedPoint(point); 
			Eingefangen = TRUE;
			::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			m_pIstoolDoc->SetModifiedFlag(TRUE);
		} else {
			// Benutzer will neuen Punkt einfügen
			((CVFLine*)m_pSelectedObj)->InsertPointBetween(m_AktMinAbst.point1,
														   m_AktMinAbst.point2,
														   m_AktMinAbst.SchnittPunkt);
			SetCapture();
			Eingefangen = TRUE;
			MausPos = m_AktMinAbst.SchnittPunkt;
			// Mit diesem Punkt wird gearbeitet
			m_pCurPoint = ((CVFLine*)m_pSelectedObj)->ClickedPoint(m_AktMinAbst.SchnittPunkt);
			m_pIstoolDoc->SetModifiedFlag(TRUE);
			::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
		}
	}
}

void CVFView::OnRButtonDown(UINT nFlags, CPoint point) 
{
	UpdateSelektion(&point);
	CMenu popMenu;
	point -= GetDeviceScrollPosition();
	ClientToScreen(&point);
	if (m_aktModus == MODUS_NORMAL) { 
		if (m_pSelectedObj != NULL) {
			if (m_pSelectedObj->GetRuntimeClass()->m_lpszClassName == "CVFLine") {
// Linienmenu	
				popMenu.LoadMenu(IDR_MENULINIE);
				popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN,point.x,point.y,this);
			} else if (m_pSelectedObj->GetRuntimeClass()->m_lpszClassName == "CVFSeite") {
// Seitenmenu
				if (((CVFSeite*)m_pSelectedObj)->GetPage()->GetType() == 
					CPage::PageType::PT_FORM) {
					// Formularseite
					popMenu.LoadMenu(IDR_MENUFORMULAR);
					CMenu *pMenue = popMenu.GetSubMenu(0);
					// Nur eine Pos./Neg. Nachfolgerseite zulassen
					CPage* pp = ((CVFSeite*)m_pSelectedObj)->GetPage();
					//if (CVFLib::PageRefCount(pp->GetIdNr(), 
					//	TYPE_POS, m_pLines) > 0) {
						CFormObj* pform;
						//CR_POSITIVE
						pform = CVFLib::FindFormBySeitenStr(
							pp->GetIdNr(), CFormObj::CR_POSITIVE, m_pForms);
						ASSERT (pform != NULL);
						int i;
						for(i = 0;i < MAXUDC;++i) {
							if(m_pIstoolDoc->m_shop.all_udcs[i].Name == pform->GetUdc())
								break;
						}
						int caption_respos, caption_resneg;
						CString captionp, captionn;
						if (i < MAXUDC) {
							caption_respos = m_pIstoolDoc->m_shop.all_udcs[i].Reactions[0]->CaptionID;
							captionp.LoadString(caption_respos);
							if (m_pIstoolDoc->m_shop.all_udcs[i].Reactions.GetSize() >= 2) {
								caption_resneg = m_pIstoolDoc->m_shop.all_udcs[i].Reactions[1]->CaptionID;
								captionn.LoadString(caption_resneg);
							}
						}
						pMenue->ModifyMenu(IDM_CONNPOS, MF_BYCOMMAND, IDM_CONNPOS, 
							captionp);
						if (captionn != "") {
							pMenue->ModifyMenu(IDM_CONNNEG, MF_BYCOMMAND, IDM_CONNNEG, 
								captionn);	
						} else {
							pMenue->ModifyMenu(IDM_CONNNEG, MF_BYCOMMAND, IDM_CONNNEG, 
								"Negativ nicht möglich");	
							pMenue->EnableMenuItem(IDM_CONNNEG, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);	
						}
						

						//pMenue->EnableMenuItem(IDM_CONNPOS, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
					//}
					//if (CVFLib::PageRefCount(pp->GetIdNr(), 
					//	TYPE_NEG, m_pLines) > 0) {
					//	pMenue->EnableMenuItem(IDM_CONNNEG, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
					//}
					pMenue->TrackPopupMenu(TPM_LEFTALIGN,point.x,point.y,this);				
				} else if (((CVFSeite*)m_pSelectedObj)->GetPage()->GetType() == 
					CPage::PageType::PT_INFO) {
					// Infoseite
					popMenu.LoadMenu(IDR_MENUINFOSEITE);
					popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN,point.x,point.y,this);
				}
			} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) {
// Textmenu
				popMenu.LoadMenu(IDR_MENUTEXT);
				popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN,point.x,point.y,this);
			}
		} else {
// Menue wenn nichts angeklickt wurde
			popMenu.LoadMenu(IDR_VFRIGHTCLICK);
			popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN,point.x,point.y,this);
		}
	}
	CScrollView::OnRButtonDown(nFlags, point);
}

void CVFView::OnMouseMove(UINT nFlags, CPoint point) 
{
	CSize Verschiebung;
	CRect EllipsenRect;
	point += (CSize) GetDeviceScrollPosition();

	// Cursor setzen
	if (m_aktModus == MODUS_NORMAL) ::SetCursor(m_MouseCursor_Normal);
	if (m_aktModus == MODUS_INFOSEITE ||
		m_aktModus == MODUS_FORMULAR) ::SetCursor(m_MouseCursor_Seite);
	if (m_aktModus == MODUS_LINIEPOS || 
		m_aktModus == MODUS_LINIENEG) ::SetCursor(m_MouseCursor_Linie);
	if (m_aktModus == MODUS_TEXT) ::SetCursor(m_MouseCursor_Text);
	CRect TempRect, NewRect, InvRect, AnwBereich;

	if (m_aktModus == MODUS_LINIEPOS || 
		m_aktModus == MODUS_LINIENEG) {
		POSITION pos;
		CVFSeite* pEll;
		pos = m_pSeiten->GetHeadPosition();
		while (pos) {
			pEll = m_pSeiten->GetAt(pos);
			if (pEll->ClickedOnElement(&point)) {
				m_LastPoint = point;
				if (!((CVFSeite*)m_pSelectedObj)->ClickedOnElement(&point)) 
					::SetCursor(m_MouseCursor_LinieOK);
				return;
			}
			m_pSeiten->GetNext(pos);
		} 
	} else if (Eingefangen && (m_pSelectedObj != NULL)) {
		// Verschiebung

		GetClientRect(AnwBereich);
		CPoint p1, p2, p3, p4;
		p1.y = AnwBereich.top;
		p1.x = AnwBereich.left;
		p2.y = AnwBereich.bottom;
		p2.x = AnwBereich.right;
		AnwBereich = CRect(p1, p2);
		if (AnwBereich.PtInRect((CPoint)(point - GetDeviceScrollPosition()))) {
			Verschiebung = point - MausPos;
			if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) {
				::SetCursor(m_MouseCursor_Versch);
				((CVFSeite*)m_pSelectedObj)->SetMiddlePoint(point);//>SetRectCoords(point);
				if (point.x - GetDeviceScrollPosition().x > AnwBereich.right - 25) {
					ScrollToPosition(GetScrollPosition() + CPoint(2,0));
				}
				if (point.y - GetDeviceScrollPosition().y > AnwBereich.bottom - 25) {
					ScrollToPosition(GetScrollPosition() + CPoint(0,2));
				}
				ResizeWindow();
			} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine))){
				// Wenn Linie -> aktuellen Punkt verschieben
				ASSERT (m_pCurPoint != NULL);
				::SetCursor(m_MouseCursor_Versch);
				*m_pCurPoint = point;
				if (point.x - GetDeviceScrollPosition().x > AnwBereich.right - 10) {
					ScrollToPosition(GetScrollPosition() + CPoint(2,0));
				}
				if (point.y - GetDeviceScrollPosition().y > AnwBereich.bottom - 25) {
					ScrollToPosition(GetScrollPosition() + CPoint(0,2));
				}
				ResizeWindow();
			} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) {
				if (m_aktModus == MODUS_TEXTRESIZE) {
					::SetCursor(m_MouseCursor_TextResize);	
					((CVFText*)m_pSelectedObj)->SetRightBottom(point);	
				} else {
					::SetCursor(m_MouseCursor_Versch);
					((CVFText*)m_pSelectedObj)->MoveTo(point);
				}
				if (point.x - GetDeviceScrollPosition().x > AnwBereich.right - 25) {
					ScrollToPosition(GetScrollPosition() + CPoint(2,0));
				}
				if (point.y - GetDeviceScrollPosition().y > AnwBereich.bottom - 25) {
					ScrollToPosition(GetScrollPosition() + CPoint(0,2));
				}
				ResizeWindow();
			}
		}
		CRgn invRgn;
		CRect invRect;
		CSize invDiff = CSize(100,100);
		invRect = CRect(point - invDiff, point + invDiff);
		//InvalidateRect(invRect, TRUE);
		Invalidate(TRUE);
		
		
	} 
	m_LastPoint = point;
	CScrollView::OnMouseMove(nFlags, point);
}

void CVFView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	switch (nChar) {
	case 27:			// Escape	
		this->SetToNormalModus();
		break;
	case 46:			// Entfernen
		if (m_pSelectedObj != NULL) {
			if (!m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine)))
				if (AfxMessageBox("Möchten Sie das gewählte Objekt\nwirklich löschen?",
					MB_YESNO) == IDYES) {
					if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) {
						OnSeiteloeschen();	
					} else 
					if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) {
						OnTextLoeschen();
					}
				}
		}
		break;
	} 

	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

/*void CVFView::OnBtnZeigerVerschieben() 
{
	m_aktModus = MODUS_NORMAL;
}*/

void CVFView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	CClientDC dc(this);
	OnPrepareDC(&dc);
	dc.DPtoLP(&point);

	if (Eingefangen) {
		ReleaseCapture();
		Eingefangen = FALSE;
		if (m_aktModus == MODUS_TEXTRESIZE) m_aktModus = MODUS_NORMAL;
	}
	
	CScrollView::OnLButtonUp(nFlags, point);
}

// Aller Elemente (Linien und Seiten) ausser pAusser werden
// als nicht selektiert markiert
void CVFView::SetAllUnselected(CObject *pAusser)
{
	POSITION pos;
	CVFSeite* ptemp;
	CVFLine* pline;
	CVFText* ptext;

	pos = m_pSeiten->GetHeadPosition();
	while (pos) {
		ptemp = m_pSeiten->GetAt(pos);
		if (pAusser == (CObject*)ptemp) {
			(ptemp)->SetSelected(TRUE);
		} else {
			(ptemp)->SetSelected(FALSE);
		}
		m_pSeiten->GetNext(pos);
	}

	pos = m_pLines->GetHeadPosition();
	while (pos) {
		pline = m_pLines->GetAt(pos);
		if (pAusser == (CObject*)pline) {
			(pline)->SetSelected(TRUE);
		} else {
			(pline)->SetSelected(FALSE);
		}
		m_pLines->GetNext(pos);
	}

	pos = m_pTexts->GetHeadPosition();
	while (pos) {
		ptext = m_pTexts->GetAt(pos);
		if (pAusser == (CObject*)ptext) {
			(ptext)->SetSelected(TRUE);
		} else {
			(ptext)->SetSelected(FALSE);
		}
		m_pTexts->GetNext(pos);
	}
}

void CVFView::OnSeiteloeschen()
{
	CTabView* ptview = m_pIstoolDoc->m_pTabView;

	if (m_pSelectedObj != NULL) {
		if (m_pSelectedObj->GetRuntimeClass()->m_lpszClassName == "CVFSeite") {
			if (AfxMessageBox("Möchten Sie die ausgewählte Seite wirklich löschen?", MB_YESNO) != IDYES) return; 

			CPage *page = ((CVFSeite*)m_pSelectedObj)->GetPage();
			
			if (page) {
				if (ptview->DeletePage(page)) {
					Invalidate(TRUE);
					ptview->SubCatDirtyFlag = TRUE;
					
					m_pIstoolDoc->SetModifiedFlag();
					// Kompletten Treeview neu aufbauen
					ptview->m_t_cat.DeleteAllItems();
					m_pIstoolDoc->UpdateAllViews(NULL, 0, NULL);
				}
			}
		}
	}
}

void CVFView::OnUpdateSeiteloeschen(CCmdUI* pCmdUI) 
{
	
}

void CVFView::OnLiniebegradigen() 
{
	((CVFLine*)m_pSelectedObj)->Begradigen();
	m_pIstoolDoc->SetModifiedFlag(TRUE);
	Invalidate(TRUE);
}

void CVFView::OnUpdateLiniebegradigen(CCmdUI* pCmdUI) 
{
	
}

void CVFView::OnLinieloeschen() 
{
}

void CVFView::OnUpdateLinieloeschen(CCmdUI* pCmdUI) 
{
	
}

void CVFView::OnConnneg() 
{
	m_aktModus = MODUS_LINIENEG;
	ASSERT(m_pSelectedObj != NULL);
	ASSERT(m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite)));
	m_pPage1 = ((CVFSeite*) m_pSelectedObj)->GetPage();
}

void CVFView::OnUpdateConnneg(CCmdUI* pCmdUI) 
{
	
}

void CVFView::OnConnpos() 
{
	m_aktModus = MODUS_LINIEPOS;
	ASSERT(m_pSelectedObj != NULL);
	ASSERT(m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite)));
	m_pPage1 = ((CVFSeite*) m_pSelectedObj)->GetPage();
}

void CVFView::OnUpdateConnpos(CCmdUI* pCmdUI) 
{
	
}

void CVFView::SetToNormalModus()
{
	m_aktModus = MODUS_NORMAL;
	::SetCursor(m_MouseCursor_Normal);
}

void CVFView::Serialize(CArchive& ar) 
{
	if (ar.IsStoring())
	{	// Code wird gespeichert
	}
	else
	{	// Code wird geladen
	}
}

void CVFView::OnTimer(UINT nIDEvent) 
{
	//Invalidate(TRUE);
	CScrollView::OnTimer(nIDEvent);
}

BOOL CVFView::OnEraseBkgnd(CDC* pDC) 
{
		
	//return CScrollView::OnEraseBkgnd(pDC);
	return FALSE;
}

void CVFView::OnNeueInfoSeite() 
{
	m_aktModus = MODUS_INFOSEITE;
}

void CVFView::OnNeueFormSeite()
{
	m_aktModus = MODUS_FORMULAR;
}

void CVFView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) {
	
}

// Alle Daten neu abgleichen 
void CVFView::ReloadAll()
{
	int i = 1;

	CVFSeiteList seiten, useiten;
	CVFLineList lines, ulines;

	// Sicherungskopie der vorhanden Daten
	if (m_pSeiten->GetCount() != 0) {
		CVFLib::CopyList((CObList*)&seiten, (CObList*)m_pSeiten);
		m_pSeiten->RemoveAll();
	}
	if (m_pLines->GetCount() != 0) {
		CVFLib::CopyList((CObList*)&lines, (CObList*)m_pLines);
		m_pLines->RemoveAll();
	}
	
	CPoint point = CPoint(0, 50);	
	CPage *pPage, *pPage2;
	CFormObj* pForm;
	POSITION pos;
	CString pagenr;
	CVFSeite *pSeite, *pSeite2;
	
	// Erst mal alle Seiten einlesen
	// (Nur Formulare und Infoseiten)
	pos = m_pPages->GetHeadPosition();
	while (pos != NULL) {
		pPage = m_pPages->GetAt(pos);
		if ((pPage->GetIntIdNr() > START_INFO_PAGE) && (pPage->GetIntIdNr() < END_FORM_PAGE)) {
			CVFSeite *seite = CVFLib::FindSeiteByPageNr(
				pPage->GetIdNr(), &seiten);

			// Schon vorhanden ?
			if (seite != NULL) {
				seite->SetPage(pPage);
				m_pSeiten->AddTail(seite);
			// Sonst neu anlegen
			} else {
				pSeite = new CVFSeite((int)pPage->GetType());
				pSeite->SetPage(pPage);
				pSeite->SetMiddlePoint(CPoint(-1, -1));
				useiten.AddTail(pSeite);
				i++;
			}
		}
		m_pPages->GetNext(pos);
	}

	// Jetzt die noch nicht positionierten Seiten (useiten)
	// platzieren
	PosSeitenErstmals(&useiten);

	// Dann Verbindungen anlegen
	pos = m_pForms->GetHeadPosition();
	while (pos != NULL) {
		pForm = m_pForms->GetAt(pos);
		pagenr = pForm->GetPageRef();


		// Seite gelöscht, aber in myforms nicht gelöscht !!!!!!!!
		if (CVFLib::FindSeiteByPageNr(pForm->GetPageRef(),
			m_pSeiten) == NULL) { 
			m_pForms->GetNext(pos);
			continue;
		}
		if (CVFLib::FindSeiteByPageNr(pForm->GetNextPage(),
			m_pSeiten) == NULL) { 
			m_pForms->GetNext(pos);
			continue;
		}

		CVFLine *line;
		line = CVFLib::FindLineBySeitenStr(pagenr,
			pForm->GetNextPage(), pForm->rtype, &lines);

		if (line != NULL) {
			CVFSeite* pfirstpage;
			// Schon vorhanden
			line->SetFormObj(pForm);
			pfirstpage = CVFLib::FindSeiteByPageNr(
				pForm->GetPageRef(), m_pSeiten);
			pfirstpage->m_UDC = pForm->GetUdc();
			line->SetFirstSeite(pfirstpage);
			line->SetLastSeite(CVFLib::FindSeiteByPageNr(
				pForm->GetNextPage(), m_pSeiten));
			m_pLines->AddTail(line);
		} else {
			// Muss neu angelegt werden
			if (pForm->GetNextPage() != "0") {
				if ((pForm->GetIntIdNr() > START_INFO_PAGE) && (pForm->GetIntIdNr() > START_INFO_PAGE)){
					pPage = CVFLib::FindPageByPageNr(pagenr, m_pPages);

					ASSERT(pPage != NULL);

					// Neue Seite angelegt
					pSeite = CVFLib::FindSeiteByPageNr(pagenr, m_pSeiten);
					ASSERT(pSeite != NULL);

					// Endseite einfügen
					pagenr = pForm->GetNextPage();
					if ((pForm->GetIntIdNr() > START_INFO_PAGE) && (pForm->GetIntIdNr() > START_INFO_PAGE)) {
					
						// Zugehörige Verbindung anlegen
						pPage2 = CVFLib::FindPageByPageNr(pagenr, m_pPages);
						ASSERT(pPage2 != NULL);
						pSeite2 = CVFLib::FindSeiteByPageNr(pagenr, m_pSeiten);
						ASSERT(pSeite2 != NULL);

						CVFLine *pnewline = new CVFLine;
					
						pnewline->AddPoint(pSeite->GetMiddlePoint());
						pnewline->AddPoint(pSeite2->GetMiddlePoint());
						pnewline->SetFormObj(pForm);
						pSeite->m_UDC = pForm->GetUdc();
						pnewline->SetFirstSeite(pSeite);
						pnewline->SetLastSeite(pSeite2);
						pnewline->m_Dummy = FALSE;
						pSeite2->m_pPrevSeite = (CObject*) pSeite;
					
						if (pnewline != NULL) {
							m_pLines->AddTail(pnewline);
						}
					}

				}
				// Sonst Dummy Form
			}
		}
		m_pForms->GetNext(pos);
	}

	// UDC-Typen korrigieren
	pos = m_pSeiten->GetHeadPosition();
	while (pos) {
		pSeite = m_pSeiten->GetAt(pos);
		if (pSeite->m_UDC == "") {
			pForm = CVFLib::FindFormBySeitenStr(
				pSeite->GetPage()->GetIdNr(), CFormObj::CR_POSITIVE, m_pForms);
			if (pForm == NULL) 
				pForm = CVFLib::FindFormBySeitenStr(
					pSeite->GetPage()->GetIdNr(), CFormObj::CR_NEGATIVE, m_pForms);
			if (pForm != NULL) 
				pSeite->m_UDC = pForm->GetUdc();
		}
		m_pSeiten->GetNext(pos);
	}
	// Dadurch werden die korrekten Scrollpositionen angezeigt
	// ansonsten würden bei der allerersten Ansicht die Scrollbars
	// auf einer Grösse von 900x900 stehen, obwohl auch Elemente
	// ausserhalb dieses Bereiches existieren.
	ResizeWindow();
}

void CVFView::SeitenEigenschaften(CPage* p)
{
	BOOL bForm = (p->GetType()==CPage::PageType::PT_FORM);
	if (bForm) { //Formular
		CSeiteFormularSheet ps(IDS_SEITE_FORMULAR_CAPTION);
		ps.form_page = p;
		POSITION pos = (m_pIstoolDoc->myforms).GetHeadPosition();
		while (pos) {
			CFormObj* pf = (m_pIstoolDoc->myforms).GetAt(pos);
			if ((CString)p->GetIdNr() == (CString) pf->GetPageRef()) {
				if (pf->rtype == CFormObj::CResultState::CR_POSITIVE)
					ps.positive_form = pf;
				else 
					ps.negative_form = pf;
			}
			(m_pIstoolDoc->myforms).GetNext(pos);
		}

		ps.m_pdoc = m_pIstoolDoc;
		ps.m_VorlagenVerz = m_pIstoolDoc->m_shop.m_Catalog;
		if (ps.DoModal() == IDOK) {
			m_pIstoolDoc->SetModifiedFlag(TRUE);
			m_pIstoolDoc->UpdateAllViews(NULL);
			Invalidate(TRUE);
		}
	} else { //normale Seite
		CSeiteSheet PageDlg(p); 
		PageDlg.m_VorlagenVerz =m_pIstoolDoc->m_shop.m_Catalog;
		if (PageDlg.DoModal() == IDOK) {
			m_pIstoolDoc->SetModifiedFlag(TRUE);
			m_pIstoolDoc->UpdateAllViews(NULL);
			Invalidate(TRUE);
		}
	}
}

void CVFView::OnLButtonDblClk(UINT nFlags, CPoint point) {
	POSITION pos;
	CVFSeite *pseite;
	CPage *ppage;
	CVFText *ptext;
	
	point += (CSize) GetDeviceScrollPosition();

	pos = m_pSeiten->GetHeadPosition();
	while (pos != NULL) {
		pseite = m_pSeiten->GetAt(pos);
		if (pseite->ClickedOnElement(&point)) {
			ppage = (CPage*)pseite->GetPage();
			SeitenEigenschaften(ppage);
			return;

		}
		m_pSeiten->GetNext(pos);
	}
	
	pos = m_pTexts->GetHeadPosition();
	while (pos) {
		ptext = m_pTexts->GetAt(pos);
		if (ptext->ClickedOnElement(point)) {
			CVFInputBox dlg;
			dlg.m_Eingabe = ptext->GetText();
			if (dlg.DoModal() == IDOK) {
				ptext->SetText(dlg.m_Eingabe);
				m_pIstoolDoc->SetModifiedFlag(TRUE);
				Invalidate(TRUE);
			}
			return;
		}
		m_pTexts->GetNext(pos);
	}
}

void CVFView::OnUpdateSeiteEigenschaften(CCmdUI* pCmdUI) {

}

void CVFView::OnSeiteEigenschaften() {
	OnLButtonDblClk(0, m_LastPoint - GetDeviceScrollPosition());
}

///////////////////////////////////////////////////////////////////
// Funktion: m_pSelectedObj wird gesetzt und alles neu gezeichnet
///////////////////////////////////////////////////////////////////
// Ergebnis: 1 (Objekt war schon selektiert),
//           0 (Objekt war noch nicht markiert)
//			 -1 (Nichts geklickt)
///////////////////////////////////////////////////////////////////
int CVFView::UpdateSelektion(CPoint *point)
{
	if (!(m_aktModus == MODUS_NORMAL ||
		  m_aktModus == MODUS_LINIEPOS ||
		  m_aktModus == MODUS_LINIENEG)) return FALSE;
	POSITION pos;
	CVFSeite *pseite;
	CVFLine *pline;

	*point += (CSize) GetDeviceScrollPosition();
	// Erst mal schauen, ob eine schon markierte Seite ein zweites mal
	// angklickt wurde (sonst "rutscht" sie wieder nach unten)
	if (m_pSelectedObj != NULL) {
		if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) {
			if (((CVFSeite*)m_pSelectedObj)->ClickedOnElement(point)) {
				SetAllUnselected(m_pSelectedObj);							 
				Invalidate(TRUE);											 
				return 1;													 
			}
		} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) {
			if (((CVFText*)m_pSelectedObj)->ClickedOnElement(*point)) {
				SetAllUnselected(m_pSelectedObj);							 
				Invalidate(TRUE);											 
				return 1;													 
			} else if (((CVFText*)m_pSelectedObj)->ClickedOnElementToResize(*point)) {
				m_aktModus = MODUS_TEXTRESIZE;
				return 1;													 
			}
		} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine))) {
			m_pCurPoint = ((CVFLine*)m_pSelectedObj)->ClickedPoint(*point);
			if (m_pCurPoint != NULL) {
				SetAllUnselected(m_pSelectedObj);
				Invalidate(TRUE);
				return 1;
			}
		}
	}

	// Seite geklickt? 
	pos = m_pSeiten->GetHeadPosition();										 
	while (pos != NULL) {													 
		pseite = m_pSeiten->GetAt(pos);										 
		if (pseite->ClickedOnElement(point) == TRUE) {	
			if ((CObject*)pseite == m_pSelectedObj) {						 
				SetAllUnselected(m_pSelectedObj);							 
				Invalidate(TRUE);											 
				return 1;													 
			} else {														
				m_pSelectedObj = (CObject*) pseite;
				SetAllUnselected(m_pSelectedObj);
				Invalidate(TRUE);
				return 0;
			}
		}
		m_pSeiten->GetNext(pos);
	}

	// Linie geklickt ?
	TVFAbstand newAbstand;
	m_AktMinAbst.abstand = -1;
	m_AktMinAbst.m_pLineObj = NULL;

	pos = m_pLines->GetHeadPosition();
	while (pos != NULL) {
		pline = (CVFLine*) m_pLines->GetAt(pos);
		m_pCurPoint = pline->ClickedPoint(*point);
		if (m_pCurPoint != NULL) {	// Einer der Punkte der 
									// Linie angeklickt
			if (m_pSelectedObj == (CObject*) pline) {
				SetAllUnselected(m_pSelectedObj);
				Invalidate(TRUE);
				return 1;
			} else {
				m_pSelectedObj = (CObject*) pline;
				SetAllUnselected(m_pSelectedObj);
				Invalidate(TRUE);
				return 0;
			}
		}  
		m_pLines->GetNext(pos);
	}
	pos = m_pLines->GetHeadPosition();
	while (pos != NULL) {
		pline = (CVFLine*) m_pLines->GetAt(pos);
		// Finden der Linie, die 
		// im Umkreis von point 
		// liegt
		newAbstand = pline->GetAbstand(point);
		if ((m_AktMinAbst.abstand == -1) ||
			(m_AktMinAbst.abstand > newAbstand.abstand)) {
			if (newAbstand.abstand != -1)
				m_AktMinAbst = newAbstand;
			
		}
		m_pLines->GetNext(pos);
	}
	
	if (m_AktMinAbst.abstand != -1) {
		if (m_pSelectedObj == (CObject*)m_AktMinAbst.m_pLineObj) {
			SetAllUnselected(m_pSelectedObj);
			Invalidate(TRUE);
			return 1;
		} else {
			if (m_pSelectedObj != NULL) {
				if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine))) {
					// Fehlerbehandlung bei 2 übereinanderliegenden Linien
					newAbstand = ((CVFLine*)m_pSelectedObj)->GetAbstand(point);
					if ((newAbstand.abstand <= m_AktMinAbst.abstand) && 
						(newAbstand.abstand != -1)) {
						m_AktMinAbst = newAbstand;
						SetAllUnselected(m_pSelectedObj);
						Invalidate(TRUE);
						return 1;
					}
				}
			}
			m_pSelectedObj = m_AktMinAbst.m_pLineObj;
			SetAllUnselected(m_pSelectedObj);
			Invalidate(TRUE);
			return 0;
		}
	}

	
	CVFText* ptext;
	// Texte untersuchen
	pos = m_pTexts->GetHeadPosition();										 
	while (pos != NULL) {													 
		ptext = m_pTexts->GetAt(pos);										 
		if (ptext->ClickedOnElement(*point) == TRUE) {	
			if ((CObject*)ptext == m_pSelectedObj) {
				if (((CVFText*)m_pSelectedObj)->ClickedOnElementToResize(*point)) 
					m_aktModus = MODUS_TEXTRESIZE;
				SetAllUnselected(m_pSelectedObj);							 
				Invalidate(TRUE);											 
				return 1;													 
			} else {														
				m_pSelectedObj = (CObject*) ptext;
				SetAllUnselected(m_pSelectedObj);
				Invalidate(TRUE);
				return 0;
			}
		}
		m_pTexts->GetNext(pos);
	}


	// Gar nix angeklickt
	m_pSelectedObj = NULL;
	SetAllUnselected(NULL);
	Invalidate(TRUE);
	return -1;
}

// Wenn Seiten noch nicht dargestellt worden sind
// hier alle erstmalig positionieren
void CVFView::PosSeitenErstmals(CVFSeiteList *pseiten)
{
	if (pseiten->GetCount() == 0) return;
	CTypedPtrList < CObList, CVFSeite*> pnorm;	// Seiten mit Vorgänger
	POSITION pos, pos1;
	CFormObj* pform;
	CVFSeite* pseite;
	CString temp;

	pos = m_pForms->GetHeadPosition();
	while (pos != NULL) {
		pform = m_pForms->GetAt(pos);
		temp = pform->GetNextPage();
		pseite = CVFLib::FindSeiteByPageNr(temp,
			pseiten);
		if (pseite != NULL) {
			pos1 = pseiten->Find(pseite, NULL);
			ASSERT (pos1 != NULL);
			pnorm.AddTail(pseite);
			pseiten->RemoveAt(pos1);
		}
		m_pForms->GetNext(pos);
	}

	// Unterste Darstellung finden
	int akt = 0, max = 0;
	pos = m_pSeiten->GetHeadPosition();
	while (pos != NULL) {
		pseite = m_pSeiten->GetAt(pos);
		akt = pseite->GetMiddlePoint().y;
		if (akt >= max) max = akt;
		m_pSeiten->GetNext(pos);
	}
	max += 100;

	int i = 0;
	pos = pseiten->GetHeadPosition();
	while (pos != NULL) {
		pseite = pseiten->GetAt(pos);
		pseite->SetMiddlePoint(CPoint(100, i*100 + max));		
		m_pSeiten->AddTail(pseite);
		pseiten->GetNext(pos);
		i++;
	}

	i = 0;
	pos = pnorm.GetHeadPosition();
	while (pos != NULL) {
		pseite = pnorm.GetAt(pos);
		pseite->SetMiddlePoint(CPoint(300, i*100 + max));		
		m_pSeiten->AddTail(pseite);
		pnorm.GetNext(pos);
		i++;
	}

	pnorm.RemoveAll();
	pseiten->RemoveAll();
}

// Markiert eine Seite und stellt diese dar
void CVFView::CenterPage(CPage *pPage)
{
	if (pPage == NULL) return;
	CVFSeite* pSeite;
	pSeite = CVFLib::FindSeiteByPageNr(pPage->GetIdNr(), m_pSeiten);
	ASSERT(pSeite != NULL);
	CPoint p = pSeite->GetMiddlePoint();
	SetAllUnselected((CObject*) pSeite);
	CRect rect;
	GetClientRect(rect);
	CPoint diff = GetDeviceScrollPosition();
	CSize PUFFER = CSize(100, 50);
	rect.SetRect(rect.TopLeft() + diff, rect.BottomRight() + diff);
	if (!rect.PtInRect(p)) ScrollToPosition(p- PUFFER);
	Invalidate(TRUE);
}

BOOL CVFView::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	

	return CView::OnCommand(wParam, lParam);
}


void CVFView::ResizeWindow()
{
	int PUFFER = 50;

	CVFLib::_TVFMaxXYRes res;
	res = CVFLib::GetMaxSize(m_pLines, m_pSeiten);
	SetScrollSizes(MM_TEXT, CSize(res.x+PUFFER, res.y+PUFFER));
}

void CVFView::OnPrint( CDC* pDC, CPrintInfo* pInfo ) {
	// Zuordnungen neu laden
	this->ReloadAll();
	
	POSITION pos;
	
	// Seite in Liste aller Seiten / Linien nach oben bringen
	// --> damit sie bei Verschiebung nicht unter eine
	//	   andere "rutscht"
	if (m_pSelectedObj != NULL) {
		if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFSeite))) {
			pos = m_pSeiten->Find((CVFSeite*)m_pSelectedObj, NULL);
			if (pos == NULL) {
				m_pSelectedObj = NULL;
			} else {
				m_pSeiten->RemoveAt(pos);
				m_pSeiten->AddTail((CVFSeite*)m_pSelectedObj);
			}
		} else if (m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFLine))) {
			pos = m_pLines->Find((CVFLine*)m_pSelectedObj, NULL);
			if (pos == NULL) {
				m_pSelectedObj = NULL;
			} else {
				m_pLines->RemoveAt(pos);
				m_pLines->AddTail((CVFLine*)m_pSelectedObj);
			}
		}
	}

	CPoint point;
	
	CVFLine* line;
	CVFSeite *pSeite;
	
	int _den_ = 100;	// Stauchungsfaktor
	
	CVFLib::TVFMaxXYRes max = CVFLib::GetMaxSize(m_pLines, m_pSeiten);
	int pixel = pDC->GetDeviceCaps(HORZRES);
	int logpixel = pDC->GetDeviceCaps(LOGPIXELSX);
	while (MulDiv(max.x + 100, pDC->GetDeviceCaps(LOGPIXELSY), _den_) > pixel)
		_den_++;
	
	// Zeichnen aller Linien
	pos = m_pLines->GetHeadPosition();
	while (pos != NULL) {
		line = (CVFLine*) m_pLines->GetAt(pos);	
		line->Zeichne(pDC, TRUE, _den_);
		m_pLines->GetNext(pos);
	}	
		
	// Zeichnen aller Seiten
	CDC* pViewDC = this->GetDC();
	pos = m_pSeiten->GetHeadPosition();
	while (pos != NULL) {
		pSeite = m_pSeiten->GetAt(pos);
		pSeite->Zeichne(pDC, pViewDC, TRUE, _den_);
		m_pSeiten->GetNext(pos);
	}	

	CVFText* ptext;
	// Zeichnen der Texte
	pos = m_pTexts->GetHeadPosition();
	while (pos != NULL) {
		ptext = m_pTexts->GetAt(pos);
		ptext->Zeichne(pDC, pDC, TRUE, _den_);
		m_pTexts->GetNext(pos);
	}	
}

void CVFView::OnNeuerText() {
	m_aktModus = MODUS_TEXT;
}

void CVFView::OnTextEigenschaften() {
	if (m_pSelectedObj == NULL) return;
	if (!m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) return;

	CVFText* pText = (CVFText*)m_pSelectedObj;
	
	CVFInputBox dlg;
	dlg.m_Eingabe = pText->GetText();
	if (dlg.DoModal() == IDOK) {
		pText->SetText(dlg.m_Eingabe);
		m_pIstoolDoc->SetModifiedFlag(TRUE);
		Invalidate(TRUE);
	}
}

void CVFView::OnTextLoeschen() {
	if (m_pSelectedObj == NULL) return;
	if (!m_pSelectedObj->IsKindOf(RUNTIME_CLASS(CVFText))) return;

	CVFText* pText = (CVFText*)m_pSelectedObj;
	POSITION pos = m_pTexts->Find(pText, NULL);
	ASSERT (pos != NULL);
	m_pTexts->RemoveAt(pos);
	delete pText;
	m_pSelectedObj = NULL;
	Invalidate(TRUE);
}