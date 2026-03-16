
// lampaView.cpp : implementation of the ClampaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "lampa.h"
#endif

#include "lampaDoc.h"
#include "lampaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define TORAD 3.14159 / 180.0f
#define TODEG 180.0f / 3.14159

// ClampaView

IMPLEMENT_DYNCREATE(ClampaView, CView)

BEGIN_MESSAGE_MAP(ClampaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// ClampaView construction/destruction

ClampaView::ClampaView() noexcept
{
	// TODO: add construction code here
	baza = new DImage();
	baza->Load(CString("base.png"));
	ruka1 = new DImage();
	ruka1->Load(CString("arm1.png"));
	ruka2 = new DImage();
	ruka2->Load(CString("arm2.png"));
	glava = new DImage();
	glava->Load(CString("head.png"));
	pozadina = new DImage();
	pozadina->Load(CString("pozadina.jpg"));
	bazaSenka = new DImage();
	bazaSenka->Load(CString("base_shadow.png"));
	ruka1Senka = new DImage();
	ruka1Senka->Load(CString("arm1_shadow.png"));
	ruka2Senka = new DImage();
	ruka2Senka->Load(CString("arm2_shadow.png"));
	glavaSenka = new DImage();
	glavaSenka->Load(CString("head_shadow.png"));
	ruka1Rot = 0;
	ruka2Rot = 0;
	glavaRot = 0;
	step = 10;
}

ClampaView::~ClampaView()
{
	if (baza) delete baza;
	if (ruka1) delete ruka1;
	if (ruka2) delete ruka2;
	if (glava) delete glava;
	if (pozadina) delete pozadina;
	if (bazaSenka) delete bazaSenka;
	if (ruka1Senka) delete ruka1Senka;
	if (ruka2Senka) delete ruka2Senka;
	if (glavaSenka) delete glavaSenka;
}

BOOL ClampaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// ClampaView drawing

void ClampaView::OnDraw(CDC* pDC)
{
	ClampaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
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
	DrawLamp(memDC, false);
	

	memDC->SetWorldTransform(&staraForma);
	memDC->SetGraphicsMode(gm);
	
	pDC->BitBlt(0, 0, ekran.Width(), ekran.Height(), memDC, 0, 0, SRCCOPY);
	memDC->SelectObject(oldBitmap);
	memDC->DeleteDC();
	delete memDC;
}


// ClampaView printing

BOOL ClampaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void ClampaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void ClampaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// ClampaView diagnostics

#ifdef _DEBUG
void ClampaView::AssertValid() const
{
	CView::AssertValid();
}

void ClampaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

ClampaDoc* ClampaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(ClampaDoc)));
	return (ClampaDoc*)m_pDocument;
}
#endif //_DEBUG


// ClampaView message handlers


void ClampaView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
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

void ClampaView::Rotate(CDC* pDC, float angle, bool rightMultiply)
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

void ClampaView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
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

void ClampaView::DrawBackground(CDC* pDC)
{
	CRect ekran;
	GetClientRect(&ekran);

	int dx = (ekran.Width() - pozadina->Width()) / 2;
	int dy = ekran.Height() - pozadina->Height();

	CRect src(0, 0, pozadina->Width(), pozadina->Height());
	CRect dst(dx, dy, ekran.Width() - dx, ekran.Height());

	pozadina->Draw(pDC, src, dst);
}

void ClampaView::DrawImgTransparent(CDC* pDC, DImage* pImage)
{
	BYTE* bits = pImage->GetDIBBits();
	COLORREF color = RGB(bits[2], bits[1], bits[0]);

	CRect rect(0, 0, pImage->Width(), pImage->Height());

	pImage->DrawTransparent(pDC, rect, rect, color);
}

void ClampaView::DrawLampBase(CDC* pDC, bool bIsShadow)
{
	//XFORM form;
	//pDC->GetWorldTransform(&form);
	CRect ekran;
	GetClientRect(&ekran);
	//DrawImgTransparent(pDC, baza);
	Translate(pDC, ekran.Width() / 2, ekran.Height() / 5 * 4, false);
	DrawImgTransparent(pDC, baza);
	//Translate(pDC, 15, baza->Height() / 2, false);
	Rotate(pDC, -90, false);
	Translate(pDC, -baza->Width() / 2 + 50, baza->Height() / 2 + 55, false);
//	pDC->SetWorldTransform(&form);
}

void ClampaView::DrawLampArm1(CDC* pDC, bool bIsShadow)
{
	//Translate(pDC, 50, 55, false);

	Translate(pDC, 58, 61, false);
	Rotate(pDC, 40 + ruka1Rot, false);
	Translate(pDC, -58, -61, false);
	
	
	//Rotate(pDC, 30, false);
	DrawImgTransparent(pDC, ruka1);
	
	//pDC->SetWorldTransform(&form);
	
	

}

void ClampaView::DrawLampArm2(CDC* pDC, bool bIsShadow)
{
	//Translate(pDC, -50, -55, false);
	Translate(pDC, 270, 21, false); // ove koordinate se ne poklapaju wtf 309, 61 je pisalo u zadatak

	Translate(pDC, 36, 40, false);
	Rotate(pDC, ruka2Rot - 90, false);
	Translate(pDC, -36, -40, false);

//	Translate(pDC, 40, -30, false);
	DrawImgTransparent(pDC, ruka2);
}

void ClampaView::DrawLampHead(CDC* pDC, bool bIsShadow)
{
	Translate(pDC, 100, -60, false);

	Translate(pDC, 178, 100, false);
	Rotate(pDC, 180 + glavaRot, false);
	Translate(pDC, -178, -100, false);
	DrawImgTransparent(pDC, glava);
}

void ClampaView::DrawLamp(CDC* pDC, bool bIsShadow)
{
	DrawLampBase(pDC, bIsShadow);
	DrawLampArm1(pDC, bIsShadow);
	DrawLampArm2(pDC, bIsShadow);
	DrawLampHead(pDC, bIsShadow);
}

void ClampaView::DrawLampShadow(CDC* pDC)
{
}

BOOL ClampaView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}


void ClampaView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == '1')
		ruka1Rot -= 10;
	if (nChar == '2')
		ruka1Rot += 10;
	if (nChar == '3')
		ruka2Rot -= 10;
	if (nChar == '4')
		ruka2Rot += 10;
	if (nChar == '5')
		glavaRot -= 10;
	if (nChar == '6')
		glavaRot += 10;
	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
