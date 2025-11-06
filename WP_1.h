#ifndef FrmExchangeH
#define FrmExchangeH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>

class TFrmExchange : public TForm
{
__published:
    TRadioGroup *RgDirection;
    TComboBox   *CbCurrency;
    TLabel      *LbCurrency;
    TLabel      *LbBuyRate;
    TLabel      *LbSellRate;
    TLabel      *LbAmount;
    TLabel      *LblResult;
    TEdit       *EdBuyRate;
    TEdit       *EdSellRate;
    TEdit       *EdAmount;
    TButton     *BtnCalc;
    TButton     *BtnClose;

    void __fastcall FormCreate(TObject *Sender);
    void __fastcall RgDirectionClick(TObject *Sender);
    void __fastcall CbCurrencyChange(TObject *Sender);
    void __fastcall BtnCalcClick(TObject *Sender);
    void __fastcall BtnCloseClick(TObject *Sender);
    void __fastcall EdNumericKeyPress(TObject *Sender, System::WideChar &Key);

private:
    TGroupBox *GbStd{nullptr};
    TLabel    *LbStdTitle{nullptr};
    TLabel    *LbStdBuy{nullptr};
    TLabel    *LbStdSell{nullptr};
    bool FInitializing{false};

    void __fastcall UpdateUI();
    void __fastcall BuildStdPanel();
    void __fastcall UpdateStdPanel();
    void __fastcall ShowStdDialogAndMaybeFill();

public:
    __fastcall TFrmExchange(TComponent* Owner);
};

extern PACKAGE TFrmExchange *FrmExchange;

#endif

