
// vrteskaView.cpp : implementation of the CvrteskaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "vrteska.h"
#endif

#include "vrteskaDoc.h"
#include "vrteskaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define TORAD 3.14159 / 180.0f
#define TODEG 180.0f / 3.14

// CvrteskaView

IMPLEMENT_DYNCREATE(CvrteskaView, CView)

BEGIN_MESSAGE_MAP(CvrteskaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CvrteskaView construction/destruction

CvrteskaView::CvrteskaView() noexcept
{
	// TODO: add construction code here
	pozadina = new DImage();
	pozadina->Load(CString("Background.jpg"));
	krug = new DImage();
	krug->Load(CString("Basket.png"));
	ruka = new DImage();
	ruka->Load(CString("Arm.png"));
	offset = alpha = beta = angle = 0;
	step = 5;
}

CvrteskaView::~CvrteskaView()
{
	if (pozadina)
		delete pozadina;
	if (krug)
		delete krug;
	if (ruka)
		delete ruka;
}

BOOL CvrteskaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CvrteskaView drawing

void CvrteskaView::OnDraw(CDC* pDC)
{
	CvrteskaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	int r = 50, l = 182;
	CRect ekran;
	GetClientRect(&ekran);

	CDC* memDC = new CDC();
	memDC->CreateCompatibleDC(pDC);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, ekran.Width(), ekran.Height());
	CBitmap* oldBitmap = memDC->SelectObject(&bmp);

	int gm = memDC->SetGraphicsMode(GM_ADVANCED);
	XFORM staraForma;
	memDC->GetWorldTransform(&staraForma);

	DrawBackground(memDC);
	//DrawArm(memDC);
	//Translate(memDC, 400, 400, false);
	//DrawBasket(memDC, r);
	//DrawBasketCouple(memDC, l, r, 0);
	//DrawPlatform(memDC, l, r, 30);
	DrawCarousel(memDC, 3 * r, r, offset, alpha, beta, angle, l);

	memDC->SetWorldTransform(&staraForma);
	memDC->SetGraphicsMode(gm);

	pDC->BitBlt(0, 0, ekran.Width(), ekran.Height(), memDC, 0, 0, SRCCOPY);
	memDC->SelectObject(oldBitmap);

	memDC->DeleteDC();
	delete memDC;
}


// CvrteskaView printing

BOOL CvrteskaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CvrteskaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CvrteskaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CvrteskaView diagnostics

#ifdef _DEBUG
void CvrteskaView::AssertValid() const
{
	CView::AssertValid();
}

void CvrteskaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

void CvrteskaView::DrawBackground(CDC* pDC)
{
	CRect ekran;
	GetClientRect(&ekran);

	int dx = (ekran.Width() - pozadina->Width()) / 2;
	int dy = ekran.Height() - pozadina->Height();

	CRect slikaRect(0, 0, pozadina->Width(), pozadina->Height());
	CRect ekranRect(dx, dy, ekran.Width() - dx, ekran.Height());

	pozadina->Draw(pDC, slikaRect, ekranRect);
}

void CvrteskaView::DrawImageTransparent(CDC* pDC, DImage* pImage)
{
	BYTE* bytes;
	bytes = pImage->GetDIBBits();
	COLORREF color(RGB(bytes[2], bytes[1], bytes[0]));

	CRect rect(0, 0, pImage->Width(), pImage->Height());
	pImage->DrawTransparent(pDC, rect, rect, color);
}

void CvrteskaView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM form;
	form.eDx = dX;
	form.eDy = dY;
	form.eM11 = 1;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = 1;
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CvrteskaView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	float angle1 = angle * TORAD;
	XFORM form;
	form.eDx = 0;
	form.eDy = 0;
	form.eM11 = cos(angle1);
	form.eM12 = sin(angle1);
	form.eM21 = -sin(angle1);
	form.eM22 = cos(angle1);
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CvrteskaView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM form;
	form.eDx = 0;
	form.eDy = 0;
	form.eM11 = sX;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = sY;
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CvrteskaView::DrawArm(CDC* pDC)
{
	XFORM form;
	pDC->GetWorldTransform(&form);

	Translate(pDC, -10, -10, false);
	DrawImageTransparent(pDC, ruka);
	//Translate(pDC, -10, -10, false);

	pDC->SetWorldTransform(&form);
}

void CvrteskaView::DrawBasket(CDC* pDC, int r)
{
	int x = krug->Width() / 2;
	int y = krug->Height() / 2;
	CFont font;
	font.CreateFontW(0.9 * r, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 0, 0, L"Verdana");
	CFont* oldFont = pDC->SelectObject(&font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextAlign(TA_CENTER | TA_BASELINE);
	COLORREF clrOld = pDC->SetTextColor(RGB(0, 0, 255));

	XFORM form;
	pDC->GetWorldTransform(&form);

	
	
	Scale(pDC, 0.675, 0.675, false);
	Translate(pDC, -x, -y, false);
	DrawImageTransparent(pDC, krug);
	pDC->SetWorldTransform(&form);
	
	Translate(pDC, 5, 10, false);
	Rotate(pDC, -30, false);
	pDC->TextOutW(0, 0, L"R_G", 3);
	
	
	
	
	//Translate(pDC, 100, 100, false);
	
	
	
	pDC->SetWorldTransform(&form);
	pDC->SetTextColor(clrOld);
	pDC->SelectObject(oldFont);
	
}

void CvrteskaView::DrawBasketCouple(CDC* pDC, int l, int r, float angle)
{
	XFORM form;
	pDC->GetWorldTransform(&form);

	Rotate(pDC, angle, false);
	Translate(pDC, l, 0, false);
	DrawBasket(pDC, r);
	//pDC->SetWorldTransform(&form);
	Translate(pDC, -l, 0, false);
	DrawBasket(pDC, r);


	Translate(pDC, 0.8 * r, 0, false);
	Rotate(pDC, -90, false);
	DrawArm(pDC);
	
	
	//pDC->SetWorldTransform(&form);
	

	pDC->SetWorldTransform(&form);
}

void CvrteskaView::DrawPlatform(CDC* pDC, int l, int r, double angle)
{
	XFORM form;
	pDC->GetWorldTransform(&form);

	Rotate(pDC, angle, false);
	DrawBasket(pDC, r);
	

	for (int i = 0; i < 360; i+=60)
	{
		pDC->SetWorldTransform(&form);
		Rotate(pDC, i, false); // za 60 stepena svaka
		Rotate(pDC, -angle, false);
		Translate(pDC, 2 * r, 0, false);
		DrawBasketCouple(pDC, l, r, 0);
	}

	pDC->SetWorldTransform(&form);
	
}

void CvrteskaView::DrawCarousel(CDC* pDC, int h, int r, double offset, double alpha, double beta, double angle, int l)
{
	CRect ekran;
	GetClientRect(&ekran);

	XFORM form;
	pDC->GetWorldTransform(&form);

	Translate(pDC, ekran.Width() / 2, ekran.Height() - h, false);
	Translate(pDC, offset, 0, false);
	Rotate(pDC, offset, false);
	DrawBasket(pDC, r);
	
	Rotate(pDC, -offset, false);
	Rotate(pDC, 180 + alpha, false);
	DrawArm(pDC);

	Translate(pDC, 0, l, false);
	Rotate(pDC, beta, false);
	DrawArm(pDC);

	Translate(pDC, 0, l, false);
	DrawPlatform(pDC, l, r, angle);



	pDC->SetWorldTransform(&form);
}

CvrteskaDoc* CvrteskaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CvrteskaDoc)));
	return (CvrteskaDoc*)m_pDocument;
}
#endif //_DEBUG


// CvrteskaView message handlers


BOOL CvrteskaView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}


void CvrteskaView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == 'Q' || nChar == 'q')
		offset += step;
	if (nChar == 'W' || nChar == 'w')
		offset -= step;
	if (nChar == 'A' || nChar == 'a')
		alpha += step;
	if (nChar == 'S' || nChar == 's')
		alpha -= step;
	if (nChar == 'D' || nChar == 'd')
		beta += step;
	if (nChar == 'F' || nChar == 'f')
		beta -= step;
	if (nChar == 'E' || nChar == 'e')
		angle += step;
	if (nChar == 'R' || nChar == 'r')
		angle -= step;
	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
