
// KolaView.cpp : implementation of the CKolaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "Kola.h"
#endif

#include "KolaDoc.h"
#include "KolaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define TO_RAD 3.14159 / 180.0f
#define TO_REG 180.0f / 3.14159
// CKolaView

IMPLEMENT_DYNCREATE(CKolaView, CView)

BEGIN_MESSAGE_MAP(CKolaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CKolaView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CKolaView construction/destruction

CKolaView::CKolaView() noexcept
{
	// TODO: add construction code here

	pozicijaAuta = 0.0f;
	ugaoNagiba = 10.0f;

	tocak = new DImage();
	tocak->Load(CString("Wheel.png"));

	reno = GetEnhMetaFile(CString("clio.emf"));

}

CKolaView::~CKolaView()
{
	if (tocak)
		delete tocak;

	if (reno)
		delete reno;
}

BOOL CKolaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CKolaView drawing

void CKolaView::OnDraw(CDC* pDC)
{
	CKolaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	// flicker
	CRect pravougaonik;
	GetClientRect(&pravougaonik);

	CDC* pMemDc = new CDC();
	pMemDc->CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, pravougaonik.Width(), pravougaonik.Height());
	CBitmap* oldBitmap = pMemDc->SelectObject(&bmp);
	

	// plavo nebo
	CBrush cetka(RGB(200, 220, 255));
	CBrush* staraCetka = pMemDc->SelectObject(&cetka);

	pMemDc->Rectangle(0, 0, pravougaonik.Width(), pravougaonik.Height());
	pMemDc->SelectObject(&staraCetka);

	XFORM staraTransformacija;
	int gm = pMemDc->SetGraphicsMode(GM_ADVANCED);
	pMemDc->GetWorldTransform(&staraTransformacija);

	DrawGround(pMemDc, ugaoNagiba);

	float sirinaAuta = 450.0f;
	float visinaAuta = sirinaAuta / 2.5;

	float ugaoTocka = TO_REG * pozicijaAuta / (2.0f * 3.14159);

	//pMemDc->GetWorldTransform(&staraTransformacija);

	Translate(pMemDc, 0.0, pravougaonik.Height(), false);
	Rotate(pMemDc, -ugaoNagiba * TO_RAD, false);
	Translate(pMemDc, sirinaAuta / 2, -visinaAuta / 2 - 38 / 2, false);

	DrawCar(pMemDc, pozicijaAuta, 0, sirinaAuta, visinaAuta);

	DrawWheel(pMemDc, pozicijaAuta - 155, 70, 38, ugaoTocka);
	DrawWheel(pMemDc, pozicijaAuta + 135, 70, 38, ugaoTocka);

	pMemDc->SetWorldTransform(&staraTransformacija);
	pMemDc->SetGraphicsMode(gm);

	// kraj antiflicker
	
	pDC->BitBlt(0, 0, pravougaonik.Width(), pravougaonik.Height(), pMemDc, 0, 0, SRCCOPY);
	pMemDc->SelectObject(&oldBitmap);
	pMemDc->DeleteDC();
	delete pMemDc;
}


// CKolaView printing


void CKolaView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM form;
	form.eM11 = sX;
	form.eM22 = sY;
	form.eDx = 0;
	form.eDy = 0;
	form.eM12 = 0;
	form.eM21 = 0;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&form, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&form, MWT_LEFTMULTIPLY);
}

void CKolaView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	XFORM form;
	form.eDx = 0;
	form.eDy = 0;
	form.eM11 = cos(angle);
	form.eM12 = sin(angle);
	form.eM21 = -sin(angle);
	form.eM22 = cos(angle);

	if (rightMultiply)
		pDC->ModifyWorldTransform(&form, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&form, MWT_LEFTMULTIPLY);
}

void CKolaView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM form;
	form.eDx = dX;
	form.eDy = dY;
	form.eM11 = 1;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = 1;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&form, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&form, MWT_LEFTMULTIPLY);
}

void CKolaView::DrawGround(CDC* pDC, float angle)
{
	CRect rect;
	GetClientRect(&rect);

	CPen* pen = new CPen(BS_SOLID, 3, RGB(128, 32, 32));
	CPen* oldPen = pDC->SelectObject(pen);

	CBrush* brush = new CBrush(HS_FDIAGONAL, RGB(128, 32, 32));
	CBrush* oldBrush = pDC->SelectObject(brush);

	COLORREF staraBoja = pDC->SetBkColor(RGB(220, 255, 192));

	POINT tacke[3];

	tacke[0].x = rect.left;
	tacke[0].y = rect.bottom;

	tacke[1].x = rect.right;
	tacke[1].y = rect.bottom;

	tacke[2].x = rect.right;
	tacke[2].y = rect.bottom - rect.Width() * tan(angle * TO_RAD);

	pDC->Polygon(tacke, 3);

	pDC->SetBkColor(staraBoja);
	pDC->SelectObject(oldBrush);
	delete brush;
	pDC->SelectObject(oldPen);
	delete pen;
}

void CKolaView::DrawCar(CDC* pDC, int x, int y, int w, int h)
{
	pDC->PlayMetaFile(reno, CRect(x + w / 2, y - h / 2, x - w / 2, y + h / 2));
}

void CKolaView::DrawWheel(CDC* pDC, int x, int y, int r, float angle)
{
	XFORM staraTransformacija;
	pDC->GetWorldTransform(&staraTransformacija);

	Translate(pDC, (float)x, (float)y, false);
	Rotate(pDC, angle, false);

	int dx = 52, dy = 15, w = 376;

	CRect izvorniKvadrat(dx, dy, dx + w, dy + w);
	CRect izlazniKvadrat(-r, -r, r, r);
	tocak->DrawTransparent(pDC, izvorniKvadrat, izlazniKvadrat, RGB(255, 255, 255));

	pDC->SetWorldTransform(&staraTransformacija);
}

void CKolaView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CKolaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CKolaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CKolaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CKolaView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CKolaView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CKolaView diagnostics

#ifdef _DEBUG
void CKolaView::AssertValid() const
{
	CView::AssertValid();
}

void CKolaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CKolaDoc* CKolaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CKolaDoc)));
	return (CKolaDoc*)m_pDocument;
}
#endif //_DEBUG


// CKolaView message handlers


void CKolaView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == VK_LEFT)
	{
		pozicijaAuta -= 10.0f;
		if (pozicijaAuta < 0.0f)
			pozicijaAuta = 0.0f;
		Invalidate();
	}
	if (nChar == VK_RIGHT)
	{
		pozicijaAuta += 10.0f;
		Invalidate();
	}
	if (nChar == VK_UP)
	{
		pozicijaAuta = 0.0f;
		ugaoNagiba += 1.0f;
		if (ugaoNagiba > 80.0f)
			ugaoNagiba = 80.0f;
		Invalidate();
	}
	if (nChar == VK_DOWN)
	{
		pozicijaAuta = 0.0f;
		ugaoNagiba -= 1.0f;
		if (ugaoNagiba < -10.0f)
			ugaoNagiba = -10.0f;
		Invalidate();
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CKolaView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
