#pragma once

#include "../OSModuleCalc/OSModuleCalc.h"
#include "QZmqPush.h"

class ModuleXK : public OSModuleCalc
{
    Q_OBJECT

    Q_PLUGIN_METADATA(IID"201.ModuleXK")

public:
    ModuleXK();

private:
    void calcInstance();

    enum
    {
        INDEX_ABILITY_JD = 0,   //ji dong
        INDEX_ABILITY_FH,       //fang hu
        INDEX_ABILITY_GZ,       //gan zhi
        INDEX_ABILITY_XK,       //xin kong
        INDEX_ABILITY_HL,       //huo li
        INDEX_ABILITY_XH,       //xu hang
        INDEX_ABILITY_JS,       //jia shu
        INDEX_ABILITY_ZD,       //zhi dong
        INDEX_ABILITY_ZX,       //zhuan xiang
        INDEX_ABILITY_GJ,       //gao jing
        INDEX_ABILITY_SF,       //san fang
        INDEX_ABILITY_GR,       //gan rao
        INDEX_ABILITY_SB,       //shi bie
        INDEX_ABILITY_LJ,       //lan jie
        INDEX_ABILITY_YB,       //yi bao
        INDEX_ABILITY_LD,       //lei da
        INDEX_ABILITY_ZS,       //zhou shi
        INDEX_ABILITY_CJ,       //che ju
        INDEX_ABILITY_BG,       //bai guang
        INDEX_ABILITY_HW,       //hong wai
        INDEX_ABILITY_GD,       //guan dao
        INDEX_ABILITY_YY,       //yu yin
        INDEX_ABILITY_SP,       //shi pin
        INDEX_ABILITY_BW,       //bao wen
        INDEX_ABILITY_WX,       //wei xin
        INDEX_ABILITY_XT,       //xie tong
        INDEX_ABILITY_CK,       //chao kong
        INDEX_ABILITY_GDA,       //gong dan
        INDEX_ABILITY_SD,       //shuo ding
        INDEX_ABILITY_DL,       //dan liang
        INDEX_ABILITY_FS,       //fa she
        INDEX_ABILITY_GM,       //guan miao

        INDEX_ABILITY_NUMBERS
    };

    void updateAbility();

    enum
    {
        INDEX_STATUS_RLW = 0,   //re li wang
        INDEX_STATUS_LTW,       //liu ti wang
        INDEX_STATUS_NLW,       //neng liang wang
        INDEX_STATUS_XXW,       //xing xi wang
        INDEX_STATUS_DLW,       //dian li wang
        INDEX_STATUS_JW,        //jia wen
        INDEX_STATUS_HR,        //huan re
        INDEX_STATUS_LQ,        //leng que
        INDEX_STATUS_TH,        //tui hua
        INDEX_STATUS_JPQ,       //jin pai qi
        INDEX_STATUS_GYQ,       //gao ya qi
        INDEX_STATUS_RY,        //ran you
        INDEX_STATUS_JY,        //ji you
        INDEX_STATUS_YYY,       //ye ya you
        INDEX_STATUS_SC,        //sheng cheng
        INDEX_STATUS_CD,        //chuan di
        INDEX_STATUS_FZ,        //fu zhai
        INDEX_STATUS_SH,        //sun hao
        INDEX_STATUS_ZhuanD,    //zhuan dong
        INDEX_STATUS_ZenD,      //zhen dong
        INDEX_STATUS_ZX,        //zhong xian
        INDEX_STATUS_YTW,       //yi tai wang
        INDEX_STATUS_GX,        //guang xian
        INDEX_STATUS_ZZW,       //zi zhu wang
        INDEX_STATUS_XTL,       //xie tong lian
        INDEX_STATUS_CKL,       //ce kong lian
        INDEX_STATUS_GY,        //gao ya
        INDEX_STATUS_ZY,        //zhong ya
        INDEX_STATUS_DY,        //di ya
        INDEX_STATUS_BH,        //bian hua
        INDEX_STATUS_CN,        //chu neng

        INDEX_STATUS_NUMBERS
    };

    void updateStatus();

    enum
    {
        INDEX_STATUS_ASSESSMENT_JK = 0,     //jian kang
        INDEX_STATUS_ASSESSMENT_ZY,         //zi yuan

        INDEX_STATUS_ASSESSMENT_NUMBERS     
    };

    void updateStatusAssessment();

    enum
    {
        INDEX_SELFCHK_RESULT_DLXT = 0,      //dong li xi tong
        INDEX_SELFCHK_RESULT_JDXT,          //ji dian xi tong
        INDEX_SELFCHK_RESULT_FDJ,           //fa dian ji
        INDEX_SELFCHK_RESULT_PDXT,           //pei dian xi tong
        INDEX_SELFCHK_RESULT_HXJA,          //he xin ji A
        INDEX_SELFCHK_RESULT_HEJB,          //he xin ji B
        INDEX_SELFCHK_RESULT_RWHXJ,         //ren wu he xin ji
        INDEX_SELFCHK_RESULT_FZXT,          //fu zhu xi tong
        INDEX_SELFCHK_RESULT_XKXT,          //xian kong xi tong
        INDEX_SELFCHK_RESULT_MHYBZZ,        //mie huo yi bao zhuang zhi
        INDEX_SELFCHK_RESULT_HJKZ,          //huang jin kong zhi 
        INDEX_SELFCHK_RESULT_TXXT,          //tong xin xi tong
        INDEX_SELFCHK_RESULT_ZHFH,          //zongINDEX_ABILITY_NUMBERS he fang hu
        INDEX_SELFCHK_RESULT_HKXT,          //huo kong xi tong
        INDEX_SELFCHK_RESULT_WQXT,          //wu qi xi tong
        INDEX_SELFCHK_RESULT_SF,            //san fang
        INDEX_SELFCHK_RESULT_BD,            //bei dou
        INDEX_SELFCHK_RESULT_QT,            //qi ta

        INDEX_SELFCHK_RESULT_NUMBERS
    };

    void updateSelfchkResult();

    void sendAbility();
    void sendStatus();
    void sendStatusAssessment();
    void sendSelfchkResult();

    float getLittleFloat(const QString& strKey);

private:

    float m_aAbility[INDEX_ABILITY_NUMBERS];
    float m_aStatus[INDEX_STATUS_NUMBERS];
    float m_aStatusAssessment[INDEX_STATUS_ASSESSMENT_NUMBERS];
    float m_aSelfchkResult[INDEX_SELFCHK_RESULT_NUMBERS];

    QZmqPush* m_pPush = NULL;

    unsigned char m_au8Buffer[200];
};
