
// 2021septView.cpp : implementation of the CMy2021septView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "2021sept.h"
#endif

#include "2021septDoc.h"
#include "2021septView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define PI 3.14159
// CMy2021septView

IMPLEMENT_DYNCREATE(CMy2021septView, CView)

BEGIN_MESSAGE_MAP(CMy2021septView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CMy2021septView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// CMy2021septView construction/destruction

CMy2021septView::CMy2021septView() noexcept
{
	// TODO: add construction code here

}

CMy2021septView::~CMy2021septView()
{
}

BOOL CMy2021septView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}
// iscrtava izvrnuti jednakokraki trougao duzine kraka side i ugla izmedju krakova alpha, boja ispune je clrFill, boja okvirne linije clrLine
void CMy2021septView::DrawTriangle(CDC* pDC, int side, int alpha, COLORREF clrFill, COLORREF clrLine)
{
	CPen* pen = new CPen(BS_SOLID, 1, clrLine);
	CPen* oldPen = pDC->SelectObject(pen);
	CBrush* brush = new CBrush(clrFill);
	CBrush* oldBrush = pDC->SelectObject(brush);

	double angle = PI - alpha * PI / 180; // proveri sto PI minus ovo a ne samo ovo
	int x = side * cos(angle / 2);
	int h = side - sin(angle / 2);
	CPoint points[3];
	points[0] = { 0, 0 };
	points[1] = { -x, -h };
	points[2] = { x, -h };
	pDC->Polygon(points, 3);

	brush->DeleteObject();
	pDC->SelectObject(oldBrush);
	pen->DeleteObject();
	pDC->SelectObject(oldPen);
}

void CMy2021septView::DrawPart(CDC* pDC, int side, int alpha, COLORREF arClrFill, COLORREF clrLine)
{
	CPen* pen = new CPen(BS_SOLID, 1, clrLine);
	CPen* oldPen = pDC->SelectObject(pen);
	CBrush* brush = new CBrush(arClrFill);
	CBrush* oldBrush = pDC->SelectObject(brush);

	pDC->BeginPath();
	double angle = PI - alpha * PI / 180;
	int x = side * cos(angle / 180);
	int h = side * sin(angle / 180);
	int ad = pDC->GetArcDirection();
	pDC->SetArcDirection(AD_CLOCKWISE);
	pDC->MoveTo(0, 0);
	pDC->ArcTo(-x, -h - x, // gornja leva tacka u koju pocinje kvadrat
				x, -h + x, // donja desna u koju se zavrsava kvadrat
			   -x, -h,     // odakle krece da se crta luk (prva tacka posle 0, 0)
				x, -h);		// gde se zavrsava luk
	pDC->EndPath();
	pDC->StrokeAndFillPath();
	pDC->SetArcDirection(ad);


	brush->DeleteObject();
	pDC->SelectObject(oldBrush);
	pen->DeleteObject();
	pDC->SelectObject(&oldPen);
}

void CMy2021septView::DrawParsol(CDC* pDC, int side, int nElem, bool bArc, COLORREF *arClrFill, COLORREF clrLine)
{
	double angle = 2 * PI / nElem;
	double angleDeg = angle * 180 / PI; // mora da se prebaci u stepeni jer gornje dve ocekuju u stepeni

	XFORM form;
	XFORM* oldForm = new XFORM();
	pDC->GetWorldTransform(oldForm);
	form.eDx = 0;
	form.eDy = 0;
	form.eM11 = sin(angle);
	form.eM12 = cos(angle);
	form.eM21 = -sin(angle);
	form.eM22 = cos(angle);
	for (int i = 0; i < nElem; i++)
	{
		pDC->ModifyWorldTransform(&form, MWT_LEFTMULTIPLY); // u svaki prolaz rotira koo sistem 
		if (bArc)
		{
			DrawPart(pDC, side, angleDeg, arClrFill[i], clrLine);
		}
		else
		{
			DrawTriangle(pDC, side, angleDeg, arClrFill[i], clrLine);
		}
	}


	pDC->SetWorldTransform(oldForm);
}

void CMy2021septView::DrawSunbed(CDC* pDC, int size, int nElem, bool bArc, COLORREF* arClrFill, COLORREF clrLine)
{
	CPen* pen = new CPen(BS_SOLID, 1, RGB(146, 212, 23));
	CPen* oldPen = pDC->SelectObject(pen);
	CBrush* brush = new CBrush(RGB(156, 232, 33));
	CBrush* oldBrush = pDC->SelectObject(brush);

	pDC->Rectangle(-size / 2, -size / 2, -0.05 * size, size / 2);
	pDC->Rectangle(0.05 * size, -size / 2, size / 2, size / 2);

	XFORM form;
	XFORM* oldForm = new XFORM();
	pDC->GetWorldTransform(oldForm);

	form.eDx = 0;
	form.eDy = -0.1 * size;
	form.eM11 = 1;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = 1;
	pDC->ModifyWorldTransform(&form, MWT_LEFTMULTIPLY);
	DrawParsol(pDC, 0.3 * size, nElem, bArc, arClrFill, clrLine);

	pDC->SetWorldTransform(oldForm);

	brush->DeleteObject();
	pDC->SelectObject(oldBrush);
	pen->DeleteObject();
	pDC->SelectObject(oldPen);
}

void CMy2021septView::DrawSunbeds(CDC* pDC, int size, int nElem, COLORREF* arClrFill, COLORREF clrLine, bool** arArc, int n, CPoint ptStart)
{
	CPoint org = pDC->GetViewportOrg(); // stara pocetna tacka
	pDC->SetViewportOrg(ptStart);

	XFORM form;
	XFORM* oldForm = new XFORM();
	pDC->GetWorldTransform(oldForm);

	form.eM11 = 1;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = 1;
	for (int i = 0; i < n; i++)
	{
		form.eDy = (size + 0.45 * size) * i;
		for (int j = 0; j < n; j++)
		{
			form.eDx = (size + 0.45 * size) * j;
			pDC->SetWorldTransform(&form);
			DrawSunbed(pDC, size, nElem, arArc[i][j], arClrFill, clrLine);
		}
	}

	pDC->SetWorldTransform(oldForm);
	pDC->SetViewportOrg(org);
}

void CMy2021septView::SaveDC(CDC* pDC, CRect rcDC, CRect rcBmp, CString sFile)
{
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, rcBmp.Width(), rcBmp.Height());

	CDC* memDC = new CDC();
	memDC->CreateCompatibleDC(pDC);
	memDC->SelectObject(bmp);

	memDC->SetGraphicsMode(GM_ADVANCED);
	memDC->BitBlt(rcBmp.left, rcBmp.top, rcBmp.Width(), rcBmp.Height(), pDC, rcDC.left, rcDC.right, SRCCOPY);

	DImage* img = new DImage(bmp);
	img->Save(sFile);
}

// CMy2021septView drawing

void CMy2021septView::OnDraw(CDC* pDC)
{
	CMy2021septDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here

	int gm = pDC->GetGraphicsMode();
	pDC->SetGraphicsMode(GM_ADVANCED);

	int n = 10;
	COLORREF* colors = new COLORREF[n];
	for (int i = 0; i < n; i++)
	{
		colors[i] = RGB((rand() * i) % 133 + 122, (rand() * i) % 43 + 212, (rand() * i) % 232 + 23);
	}
	int square = 10;
	bool** arcs = new bool* [square];
	for (int i = 0; i < square; i++)
	{
		arcs[i] = new bool[square];
	}
	for (int i = 0; i < square; i++)
	{
		for (int j = 0; j < square; j++)
		{
			arcs[i][j] = rand() % 2;
		}
	}
	CPoint start = { 50,50 };
	DrawSunbeds(pDC, 250, 8, colors, RGB(203, 212, 23), arcs, 3, start);

	SaveDC(pDC, CRect(10, 10, 50, 50), CRect(0, 0, 1000, 1000), CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2021sept\\dc.bmp"));

	pDC->SetGraphicsMode(gm);
}


// CMy2021septView printing


void CMy2021septView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CMy2021septView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CMy2021septView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CMy2021septView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CMy2021septView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CMy2021septView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CMy2021septView diagnostics

#ifdef _DEBUG
void CMy2021septView::AssertValid() const
{
	CView::AssertValid();
}

void CMy2021septView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMy2021septDoc* CMy2021septView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMy2021septDoc)));
	return (CMy2021septDoc*)m_pDocument;
}
#endif //_DEBUG


// CMy2021septView message handlers
