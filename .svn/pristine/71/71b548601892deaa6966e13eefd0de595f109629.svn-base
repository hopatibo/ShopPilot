// LineWithText.cpp: Implementierung der Klasse CLineWithText.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VFLine.h"
#include "VFSeite.h"
#include "../catobj.h"
#include "../shop.h"
#include "VFLib.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#ifndef _MATHH_
#define _MATHH_
#include <math.h>
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////
//IMPLEMENT_DYNAMIC(CVFLine, CGraphikObj)
IMPLEMENT_SERIAL( CVFLine, CVFGraphikObj , VERSIONABLE_SCHEMA | SCHEMA)

CVFLine::CVFLine()
{
	m_pPoints = new CObList;
	m_Radius = 5;
	m_pFirstSeite = NULL;
	m_pLastSeite = NULL;
	m_IsSelected = FALSE;
//	m_PointArray = NULL;
}

CVFLine::~CVFLine()
{
	CPoint* pPoint;
	while (m_pPoints->GetCount() > 0) {
		pPoint = (CPoint*)m_pPoints->RemoveTail();
		delete pPoint;
	}
	delete m_pPoints;
}

void CVFLine::Zeichne(CDC *pDC, BOOL ausg, int _den_)
{
	if (ausg == TRUE) {
		int lx = pDC->GetDeviceCaps(LOGPIXELSX),
				ly = pDC->GetDeviceCaps(LOGPIXELSY);

		//CPoint *points = (CPoint*) malloc (m_pPoints->GetCount() * sizeof(CPoint));
		m_PosNeg = m_pFormObj->rtype;
		int i = 0;
 		CVFSeite* pEll;
 		
 		// Ellipsen Verschoben?
 		pEll = GetFirstSeite();
 		SetFirstPoint(pEll->GetMiddlePoint());
 
		pEll = GetLastSeite();
 		SetLastPoint(pEll->GetMiddlePoint());

		CPoint RVektor, RVSenk;
		i = 0;
		POSITION pos = m_pPoints->GetHeadPosition();
		CPoint p1, p2;
 		
		int anzfarben = pDC->GetDeviceCaps(BITSPIXEL);

		CPen *oldPen;
		CPen *newPen2;
		CPen *newPen3;

		if (anzfarben > 1) { 
			oldPen = pDC->GetCurrentPen();
			newPen2 = new CPen(PS_SOLID, 0, RGB(200, 0, 0));
			newPen3 = new CPen(PS_SOLID, 0, RGB(100, 200, 0));
 			if (m_pFormObj->rtype == 10) {//FORM_TYP_NEGATIV) {
				pDC->SelectObject(newPen2);
			} else if (m_pFormObj->rtype == 0) {//FORM_TYP_POSITIV) {
				pDC->SelectObject(newPen3);
			}
		} else {
			oldPen = pDC->GetCurrentPen();
			newPen2 = new CPen(PS_DOT, 0, RGB(0,0,0));
			newPen3 = new CPen(PS_SOLID, 0, RGB(0,0,0));
 			if (m_pFormObj->rtype == 10) {//FORM_TYP_NEGATIV) {
				pDC->SelectObject(newPen2);
			} else if (m_pFormObj->rtype == 0) {//FORM_TYP_POSITIV) {
				pDC->SelectObject(newPen3);
			}
		}
		
		while (pos != NULL) {
			p1 = *(CPoint*)m_pPoints->GetAt(pos);
			i++;
			m_pPoints->GetNext(pos);
			if (pos != NULL) {
				p2 =  *(CPoint*)m_pPoints->GetAt(pos);
				RVektor = CPoint(p1.x - p2.x, p1.y - p2.y);
 				
				// Mittelpunkt berechnen
				int diffx, diffy;
				diffx = (RVektor.x)/2;
				diffy = (RVektor.y)/2;
				CPoint p = CPoint(diffx + p2.x, diffy + p2.y);
				DrawArrow(pDC, CVFLib::ConvToPrint(p, lx, ly, _den_), 
							   CVFLib::ConvToPrint(p1, lx, ly, _den_), 
							   MulDiv(10, lx, _den_));

			}
			i++;
 		}

 		

		// Zeichnen der Linien
		pos = m_pPoints->GetHeadPosition();
		while (pos != NULL) {
			p1 = *(CPoint*)m_pPoints->GetAt(pos);
			m_pPoints->GetNext(pos);
			if (pos == NULL) break;
			p2 = *(CPoint*)m_pPoints->GetAt(pos);
			pDC->MoveTo(CVFLib::ConvToPrint(p1, lx, ly, _den_));
			pDC->LineTo(CVFLib::ConvToPrint(p2, lx, ly, _den_));
		}

 		pDC->SelectObject(oldPen);
		delete newPen2;
		delete newPen3;
	} else {
		int anzfarben = pDC->GetDeviceCaps(BITSPIXEL);
		int aanzfarben = pDC->GetDeviceCaps(PLANES);
		m_PosNeg = m_pFormObj->rtype;
		int i = 0;
 		CVFSeite* pEll;
 		
 		// Ellipsen Verschoben?
 		pEll = GetFirstSeite();
 		SetFirstPoint(pEll->GetMiddlePoint());
 
		pEll = GetLastSeite();
 		SetLastPoint(pEll->GetMiddlePoint());

		CPoint RVektor, RVSenk;
		i = 0;
		POSITION pos = m_pPoints->GetHeadPosition();
		CPoint p1, p2;
 		
		CPen *oldPen = pDC->GetCurrentPen();
		CPen *newPen1 = new CPen(PS_DOT, 0, RGB(0, 0, 200));
		CPen *newPen2 = new CPen(PS_SOLID, 0, RGB(200, 0, 0));
		CPen *newPen3 = new CPen(PS_SOLID, 0, RGB(100, 200, 0));
 		if (IsSelected()) {
 			pDC->SelectObject(newPen1);
		} else if (m_pFormObj->rtype == 10) {//FORM_TYP_NEGATIV) {
			pDC->SelectObject(newPen2);
		} else if (m_pFormObj->rtype == 0) {//FORM_TYP_POSITIV) {
			pDC->SelectObject(newPen3);
		}
		
		while (pos != NULL) {
			p1 = *(CPoint*)m_pPoints->GetAt(pos);
			i++;
			m_pPoints->GetNext(pos);
			if (pos != NULL) {
				p2 =  *(CPoint*)m_pPoints->GetAt(pos);
				RVektor = CPoint(p1.x - p2.x, p1.y - p2.y);
 				
				// Mittelpunkt berechnen
				int diffx, diffy;
				diffx = (RVektor.x)/2;
				diffy = (RVektor.y)/2;
				CPoint p = CPoint(diffx + p2.x, diffy + p2.y);

				DrawArrow(pDC, p, p1, 10);

			}
			i++;
 		}

 		

		// Zeichnen der Linien
		pos = m_pPoints->GetHeadPosition();
		while (pos != NULL) {
			p1 = *(CPoint*)m_pPoints->GetAt(pos);
			m_pPoints->GetNext(pos);
			if (pos == NULL) break;
			p2 = *(CPoint*)m_pPoints->GetAt(pos);
			pDC->MoveTo(p1);
			pDC->LineTo(p2);
		}

 		pDC->SelectObject(oldPen);
		delete newPen1;
		delete newPen2;
		delete newPen3;
	}
}

// 1: erster P., 2: zweiter P., 0: Ne
CPoint* CVFLine::ClickedPoint(CPoint point)
{
	CPoint* pP;
	CRect rect;
	CPoint p1, p2;
	POSITION pos = m_pPoints->GetHeadPosition();
	
	while (pos != NULL) {
		pP = (CPoint*)m_pPoints->GetAt(pos);
		
		p1.x = pP->x - m_Radius; p1.y = pP->y - m_Radius;
		p2.x = pP->x + m_Radius; p2.y = pP->y + m_Radius;
		
		rect = CRect(p1, p2);
		CRgn* rgn = new CRgn;
		rgn->CreateEllipticRgnIndirect(rect);
		if (rgn->PtInRegion(point) == TRUE) {
			delete rgn;
			return pP;
		}
		delete rgn;
		m_pPoints->GetNext(pos);
	}
	return NULL;
}

// Neuen Punkt anhängen
void CVFLine::AddPoint(CPoint point)
{
	CPoint* newpoint = new CPoint;
	newpoint->x = point.x;
	newpoint->y = point.y;
	m_pPoints->AddTail((CObject*)newpoint);
}

// Abstand berechnen von point zur Linie
TVFAbstand CVFLine::GetAbstand(CPoint *point)
{
	double m, y0, y1, x0, x1, x2, y2, diffneu = 0;
	CRect rect;
	POSITION pos;
	CPoint *p1, *p2;
	TVFAbstand erg;

	erg.abstand = -1;

	pos = m_pPoints->GetHeadPosition();
	while (pos) {
		p1 = (CPoint*)m_pPoints->GetAt(pos);
		m_pPoints->GetNext(pos);
		if (pos != NULL) {
			p2 = (CPoint*)m_pPoints->GetAt(pos);
		} else break;

		// Abstandberechnung
		y0 = 0.-(double) p1->y;
		y1 = 0.-(double) p2->y;
		x0 = (double) p1->x;
		x1 = (double) p2->x;
		x2 = (double) point->x;
		y2 = 0.-(double) point->y;
		// Steigung
		if (dabs(x0 - x1) > TOLERANZBEREICH) m = (y1 - y0) / (x1 - x0);
		double xn, yn;
		
		if (dabs(x0 - x1) < TOLERANZBEREICH) {
			// Senkrecht
			xn = point->x;
			yn = point->y;
			if (((int)yn <= MaxX(p1->y, p2->y)) && 
				((int)yn >= MinX(p1->y, p2->y))) {
				diffneu = dabs(xn-x0);
			} else xn = -1;
		} else {
			// Waagerecht
			if (m == 0) {
				xn = point->x;
				if (((int)xn >= MinX(p1->x, p2->x)) && 
					((int)xn <= MaxX(p1->x, p2->x))) {
				} else xn = -1;
			} else {
				// Normalfall
				xn = (m/(m*m+1.))*(x2/m+y2+m*x0-y0);
				if ((xn < MinX(p1->x, p2->x)) || 
					(xn > MaxX(p1->x, p2->x))) xn = -1;
			}
			yn = m*(xn-x0)+y0;
			diffneu = dabs(sqrt(xn*xn + yn*yn) - sqrt(x2*x2 + y2*y2));
		}
		if ((erg.abstand == -1) || (erg.abstand > diffneu)) {
			if ((diffneu < TOLERANZBEREICH) && (xn != -1)) {
				// Neuer kleinster Abstand
				erg.abstand = diffneu;
				erg.point1 = *p1;
				erg.point2 = *p2;
				erg.SchnittPunkt = CPoint((int)xn, (int)(0.-yn));
				erg.m_pLineObj = (CObject*) this;
			}
		}
	}

	return erg;
}

double CVFLine::dabs(double x)
{
	if (x >= 0.) return x; else return 0.-x; 
}

// Punkt zwischen zwei gegebenen einfügen
void CVFLine::InsertPointBetween(CPoint p1, CPoint p2, CPoint newPoint)
{
	POSITION pos;
	CPoint* tempPoint, *nP = new CPoint;
	*nP = newPoint;
	pos = m_pPoints->GetHeadPosition();
	while (pos) {
		tempPoint = (CPoint*) m_pPoints->GetAt(pos);
		if (*tempPoint == p1) {
			m_pPoints->InsertAfter(pos, (CObject*)nP);
			return;
		}
		m_pPoints->GetNext(pos);
	}
}

int CVFLine::MinX(int x1, int x2)
{
	if (x1 < x2) return x1; else return x2;
}

int CVFLine::MaxX(int x1, int x2)
{
	if (x1 > x2) return x1; else return x2;
}

void CVFLine::SetFirstSeite(CVFSeite *pObj)
{
	m_pFirstSeite = pObj;
}

void CVFLine::SetLastSeite(CVFSeite *pObj)
{
	m_pLastSeite = pObj;
}

CVFSeite* CVFLine::GetFirstSeite()
{
	return m_pFirstSeite;
}

CVFSeite* CVFLine::GetLastSeite()
{
	return m_pLastSeite;
}

// Alle Punkte aus Anfangs- und Endpunkt löschen
void CVFLine::Begradigen()
{
	CPoint *p1, *p2;
	p1 = ((CPoint*)m_pPoints->GetHead());
	p2 = ((CPoint*)m_pPoints->GetTail());
	m_pPoints->RemoveAll();
	m_pPoints->AddHead((CObject*)p1);
	m_pPoints->AddTail((CObject*)p2);
}

void CVFLine::SetNextPage(CString x)
{
	m_StrNextPage = x;
}

CString CVFLine::GetNextPage()
{
	return m_StrNextPage;
}

void CVFLine::SetPrevPage(CString x)
{
	m_StrPrevPage = x;
}

CString CVFLine::GetPrevPage()
{
	return m_StrPrevPage;
}

CFormObj* CVFLine::GetFormObj() {
	return m_pFormObj;
}

void CVFLine::SetFormObj(CFormObj *pForm)
{
	m_pFormObj = pForm;
	SetNextPage(pForm->GetNextPage());
	SetPrevPage(pForm->GetPageRef());
}

void CVFLine::Serialize(CArchive& ar) 
{
	if (ar.IsStoring())
	{	
		ar << m_StrPrevPage;
		ar << m_StrNextPage;
		ar << m_PosNeg;
		ar << m_pPoints->GetCount();
		POSITION pos = m_pPoints->GetHeadPosition();
		CPoint tp;
		while (pos != NULL) {
			tp = *(CPoint*)m_pPoints->GetAt(pos);
			ar << tp;
			m_pPoints->GetNext(pos);
		}
	}
	else
	{	
		ar >> m_StrPrevPage;
		ar >> m_StrNextPage;
		ar >> m_PosNeg;
		int anz, i;
		ar >> anz;
		for (i = 0; i < anz; i++) {
			CPoint *tp = new CPoint;
			ar >> *tp;
			m_pPoints->AddTail((CObject*)tp);
		}
	}
}

void CVFLine::SetFirstPoint(CPoint point)
{
	CPoint* p = (CPoint*)m_pPoints->GetHead();
	*p = point;
}

void CVFLine::SetLastPoint(CPoint point)
{
	CPoint* p = (CPoint*)m_pPoints->GetTail();
	*p = point;
}

void CVFLine::DrawArrow(CDC *pdc,CPoint m_One, CPoint m_Two, double Par
						)
{
	double slopy , cosy , siny;
	slopy = atan2( float( m_One.y - m_Two.y ),
		float( m_One.x - m_Two.x ) );
	cosy = cos( slopy );
	siny = sin( slopy );

	CPoint p1, p2, p3;

	p1 = m_One;
	
	p2 = CPoint(m_One.x + int( - Par * cosy - ( Par / 2.0 * siny ) ),
				m_One.y + int( - Par * siny + ( Par / 2.0 * cosy ) )) ;
	p3 = CPoint(m_One.x + int( - Par * cosy + ( Par / 2.0 * siny ) ),
				m_One.y - int( Par / 2.0 * cosy + Par * siny ) );
	pdc->MoveTo(p1);
	pdc->LineTo(p2);
	pdc->LineTo(p3);
	pdc->LineTo(m_One);
	CPoint pa[3];
	pa[0] = p1;
	pa[1] = p2;
	pa[2] = p3;
	
	/*CRgn rgn;
	rgn.CreatePolygonRgn(pa, 3, ALTERNATE);

	COLORREF cr = pdc->GetBkColor();
	//pdc->SetBkColor(aktcr)
	pdc->FillRgn(&rgn, pdc->GetCurrentPen());
	pdc->SetBkColor(cr);*/
}
