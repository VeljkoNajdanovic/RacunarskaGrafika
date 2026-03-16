
// astronautView.cpp : implementation of the CastronautView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "astronaut.h"
#endif

#include "astronautDoc.h"
#include "astronautView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define TORAD  3.14159 / 180.0f

// CastronautView

IMPLEMENT_DYNCREATE(CastronautView, CView)

BEGIN_MESSAGE_MAP(CastronautView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

// CastronautView construction/destruction

CastronautView::CastronautView() noexcept
{
	// TODO: add construction code here
	
	for (int i = 0; i < 9; i++)
		slike[i] = new DImage();
	slike[0]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\glava.png"));
	slike[1]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\nadkolenica.png"));
	slike[2]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\nadlaktica.png"));
	slike[3]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\podkolenica.png"));
	slike[4]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\podlaktica.png"));
	slike[5]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\saka.png"));
	slike[6]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\stopalo.png"));
	slike[7]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\telo.png"));
	slike[8]->Load(CString("D:\\faks\\VII\\racunarska grafika\\blanketi\\2023klk1\\pozadina.jpg"));

	nadlakticaRot = 0;
	podlakticaRot = 0;
	sakaRot = 0;
	ceoRobotRot = 0;
	robotSX = 1;
	robotSY = 1;
	step = 5;
}

CastronautView::~CastronautView()
{
	for (int i = 0; i < 9; i++)
		delete slike[i];
}

BOOL CastronautView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CastronautView drawing

void CastronautView::OnDraw(CDC* pDC)
{
	CastronautDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	CRect prozor;
	GetClientRect(&prozor);

	CDC* memDC = new CDC();
	memDC->CreateCompatibleDC(pDC);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, prozor.Width(), prozor.Height());
	CBitmap* oldBitmap = memDC->SelectObject(&bmp);

	int gm = memDC->SetGraphicsMode(GM_ADVANCED);
	XFORM staraForma;
	memDC->GetWorldTransform(&staraForma);

	DrawBackground(memDC);

	Translate(memDC, slike[8]->Width() / 2, slike[8]->Height()/2, false);
	Rotate(memDC, ceoRobotRot, false);
	Scale(memDC, robotSX, robotSY, false);
	Translate(memDC, -slike[8]->Width() / 2, -slike[8]->Height()/2, false);
	DrawFigure(memDC);


	
	memDC->SetWorldTransform(&staraForma);
	memDC->SetGraphicsMode(gm);

	pDC->BitBlt(0, 0, prozor.Width(), prozor.Height(), memDC, 0, 0, SRCCOPY);

	memDC->SelectObject(&oldBitmap);
	memDC->DeleteDC();
	delete memDC;
}


// CastronautView printing

BOOL CastronautView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CastronautView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CastronautView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CastronautView diagnostics

#ifdef _DEBUG
void CastronautView::AssertValid() const
{
	CView::AssertValid();
}

void CastronautView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

void CastronautView::DrawBackground(CDC* pDC)
{
	CRect original(0, 0, slike[8]->Width(), slike[8]->Height());
	slike[8]->Draw(pDC, original, original);
}

void CastronautView::DrawImgTransparent(CDC* pDC, DImage* pImage)
{
	BYTE* byte = pImage->GetDIBBits();
	COLORREF color = RGB(byte[2], byte[1], byte[0]);
	CRect* rect = new CRect(0, 0, pImage->Width(), pImage->Height());
	pImage->DrawTransparent(pDC, rect, rect, color);
	
}

void CastronautView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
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

void CastronautView::Rotate(CDC* pDC, float angle, bool rightMultiply)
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

void CastronautView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM form;
	form.eM11 = sX;
	form.eM22 = sY;
	form.eDx = 0;
	form.eDy = 0;
	form.eM12 = 0;
	form.eM21 = 0;
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CastronautView::DrawHalf(CDC* pDC)
{
	DrawImgTransparent(pDC, slike[7]);// telo


	XFORM form;
	pDC->GetWorldTransform(&form);

	Translate(pDC, 25, 65, false);
	Rotate(pDC, nadlakticaRot, false);
	Translate(pDC, -35, -35, false);
	DrawImgTransparent(pDC, slike[2]);

	Translate(pDC, 22, 167, false);
	Rotate(pDC, podlakticaRot, false);
	Translate(pDC, -30, -33, false);
	DrawImgTransparent(pDC, slike[4]);

	Translate(pDC, 30, 140, false);
	Rotate(pDC, sakaRot, false);
	Translate(pDC, -25, -3, false);
	DrawImgTransparent(pDC, slike[5]);

	pDC->SetWorldTransform(&form);

	Translate(pDC, 61, 262, false);
	Translate(pDC, -29, -20, false);
	DrawImgTransparent(pDC, slike[1]);

	Translate(pDC, 30, 184, false);
	Translate(pDC, -25, -37, false);
	DrawImgTransparent(pDC, slike[3]);

	Translate(pDC, 25, 248, false);
	Translate(pDC, -20, -16, false);
	DrawImgTransparent(pDC, slike[6]);

	pDC->SetWorldTransform(&form);
}

void CastronautView::DrawFigure(CDC* pDC)
{
	DrawHead(pDC);
	XFORM form;
	pDC->GetWorldTransform(&form);

	Translate(pDC, -slike[7]->Width(), -slike[7]->Height(), false); // telo
	Translate(pDC, slike[8]->Width() / 2, slike[8]->Height() / 2, false); // pozadina
	DrawHalf(pDC);
	pDC->SetWorldTransform(&form);

	pDC->GetWorldTransform(&form);
	Translate(pDC, slike[7]->Width(), -slike[7]->Height(), false); // telo
	Translate(pDC, slike[8]->Width() / 2, slike[8]->Height() / 2, false); // pozadina
	Scale(pDC, -1, 1, false);
	DrawHalf(pDC);
	
	pDC->SetWorldTransform(&form);
}

void CastronautView::DrawHead(CDC* pDC)
{
	XFORM form;
	pDC->GetWorldTransform(&form);

	Translate(pDC, slike[8]->Width() / 2 - slike[0]->Width() / 2, slike[7]->Height()/2 - slike[0]->Height()/2, false);
	DrawImgTransparent(pDC, slike[0]);

	pDC->SetWorldTransform(&form);
}

CastronautDoc* CastronautView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CastronautDoc)));
	return (CastronautDoc*)m_pDocument;
}
#endif //_DEBUG


// CastronautView message handlers


void CastronautView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == 'A' && sakaRot + step <= 30)
		sakaRot += step;
	if (nChar == 'S' && sakaRot - step >= -10)
		sakaRot -= step;
	if (nChar == 'D' && podlakticaRot + step <= 80)
		podlakticaRot += step;
	if (nChar == 'F' && podlakticaRot - step >= -10)
		podlakticaRot -= step;
	if (nChar == 'G' && nadlakticaRot + step <= 90)
		nadlakticaRot += step;
	if (nChar == 'H' && nadlakticaRot - step >= -10)
		nadlakticaRot -= step;

	if (nChar == '1')
	{
		ceoRobotRot -= 2 * step;
		robotSX -= 0.1;
		robotSY -= 0.1;
	}
	if (nChar == '2')
	{
		ceoRobotRot += 2 * step;
		robotSX += 0.1;
		robotSY += 0.1;
	}
	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}


BOOL CastronautView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}
