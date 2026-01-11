#include "ModuleXK.h"
#include <endian.h>
#include <QDebug>

#define PUBADDR_ABILITY                         0x06D01301
#define PUBADDR_STATUS                          0x06D01302
#define PUBADDR_STATUS_ASSESSMENT               0x06D01303
#define PUBADDR_SELFCHK_RESULT                  0x06D01304

extern uint32_t g_nHealthStatus;

ModuleXK::ModuleXK()
{
    setTimePeriod(1000);

    memset(m_aAbility,          0, sizeof(float) * INDEX_ABILITY_NUMBERS);
    memset(m_aStatus,           0, sizeof(float) * INDEX_STATUS_NUMBERS);
    memset(m_aStatusAssessment, 0, sizeof(float) * INDEX_STATUS_ASSESSMENT_NUMBERS);
    memset(m_aSelfchkResult,    0, sizeof(float) * INDEX_SELFCHK_RESULT_NUMBERS);
}

float ModuleXK::getLittleFloat(const QString& strKey)
{
    uint32_t temp = getData(strKey);
    temp = __bswap_32(temp);
    float result = *(float *)&temp;
    return result;
}

void ModuleXK::updateAbility()
{
    // 计数
    int CNT_ABILITY_JD = 0;  // ji dong
    int CNT_ABILITY_FH = 0;  // fang hu
    int CNT_ABILITY_GZ = 0;  // gan zhi
    int CNT_ABILITY_XK = 0;  // xin kong
    int CNT_ABILITY_HL = 0;  // huo li
    int CNT_ABILITY_XH = 0;  // xu hang
    int CNT_ABILITY_JS = 0;  // jia shu
    int CNT_ABILITY_ZD = 0;  // zhi dong
    int CNT_ABILITY_ZX = 0;  // zhuan xiang
    int CNT_ABILITY_GJ = 0;  // gao jing
    int CNT_ABILITY_SF = 0;  // san fang
    int CNT_ABILITY_GR = 0;  // gan rao
    int CNT_ABILITY_SB = 0;  // shi bie
    int CNT_ABILITY_LJ = 0;  // lan jie
    int CNT_ABILITY_YB = 0;  // yi bao
    int CNT_ABILITY_LD = 0;  // lei da
    int CNT_ABILITY_ZS = 0;  // zhou shi
    int CNT_ABILITY_CJ = 0;  // che ju
    int CNT_ABILITY_BG = 0;  // bai guang
    int CNT_ABILITY_HW = 0;  // hong wai
    int CNT_ABILITY_GD = 0;  // guan dao
    int CNT_ABILITY_YY = 0;  // yu yin
    int CNT_ABILITY_SP = 0;  // shi pin
    int CNT_ABILITY_BW = 0;  // bao wen
    int CNT_ABILITY_WX = 0;  // wei xin
    int CNT_ABILITY_XT = 0;  // xie tong
    int CNT_ABILITY_CK = 0;  // chao kong
    int CNT_ABILITY_GDA = 0; // gong dan
    int CNT_ABILITY_SD = 0;  // shuo ding
    int CNT_ABILITY_DL = 0;  // dan liang
    int CNT_ABILITY_FS = 0;  // fa she
    int CNT_ABILITY_GM = 0;  // guan miao
    // 获取信息编码参数
    double value_xt_dpgxzhzz = getData("xt_dpgxzhzz");
    double value_xt_dphxclj2 = getData("xt_dphxclj2");
    double value_xt_dphxclj1 = getData("xt_dphxclj1");       // 底盘核心机心跳
    double value_pdzt_wtwdythsb = getData("pdzt_wtwdythsb"); // 卫通卫导配电状态
    double value_pdzt_sssssb = getData("pdzt_sssssb");       // 守时授时配电状态
    double value_zjzt_dgnfxp = getData("zjzt_dgnfxp");
    double value_zjzt_yjxkmb = getData("zjzt_yjxkmb");
    double value_zjzt_xcczmb = getData("zjzt_xcczmb");
    double value_xt_czzczmb = getData("xt_czzczmb");
    double value_xt_psczt = getData("xt_psczt");
    double value_xt_tyczmb2 = getData("xt_tyczmb2");
    double value_gzts_djbjq = getData("gzts_djbjq");
    double value_gzts_sfxt = getData("gzts_sfxt");
    double value_pdzt_fzjszz = getData("pdzt_fzjszz");
    double value_yzyczt_fdj = getData("yzyczt_fdj");
    double value_ybyczt_fdj = getData("ybyczt_fdj");
    double value_zt_zpdcf = getData("zt_zpdcf");
    double value_zt_ypdcf = getData("zt_ypdcf");
    double value_zt_gycgq = getData("zt_gycgq");
    double value_gzgj_fdj = getData("gzgj_fdj");
    double value_zt_fdj = getData("zt_fdj");
    double value_djzt_zqd = getData("djzt_zqd");
    double value_djzt_yqd = getData("djzt_yqd");
    double value_zt_cdybdj = getData("zt_cdybdj");
    double value_zydbj_cz = getData("zydbj_cz");
    double value_dbj_rhyy = getData("dbj_rhyy");
    double value_bj_bsxywg = getData("bj_bsxywg");

    double value_csgz_sbdj = getData("csgz_sbdj");
    double value_dlgz_sbdjrz = getData("dlgz_sbdjrz");
    double value_qdygz_sbdjmx = getData("qdygz_sbdjmx");
    double value_gwgz_sbdj = getData("gwgz_sbdj");
    double value_gdygz_sbdjmx = getData("gdygz_sbdjmx");
    double value_xbqsgz_zfsdj = getData("xbqsgz_zfsdj");
    double value_csgz_zfsdj = getData("csgz_zfsdj");
    double value_dlgz_zfsdjrz = getData("dlgz_zfsdjrz");
    double value_xbqsgz_yfsdj = getData("xbqsgz_yfsdj");
    double value_csgz_yfsdj = getData("csgz_yfsdj");
    double value_dlgz_yfsdjrz = getData("dlgz_yfsdjrz");
    double value_xbqsgz_zccdj = getData("xbqsgz_zccdj");
    double value_csgz_zccdj = getData("csgz_zccdj");
    double value_dlgz_zccdjrz = getData("dlgz_zccdjrz");
    double value_xbqsgz_yccdj = getData("xbqsgz_yccdj");
    double value_csgz_yccdj = getData("csgz_yccdj");
    double value_dlgz_yccdjrz = getData("dlgz_yccdjrz");
    double value_gw_xgdj = getData("gw_xgdj");
    double value_djzt_zdyb = getData("djzt_zdyb");
    double value_zt_dlcmhtcq3 = getData("zt_dlcmhtcq3");
    double value_zt_dlcmhtcq2 = getData("zt_dlcmhtcq2");
    double value_zt_dlcmhtcq1 = getData("zt_dlcmhtcq1");
    double value_pdzt_CFkzx1 = getData("pdzt_CFkzx1");
    double value_pdzt_CFkzx2 = getData("pdzt_CFkzx2");
    double value_pdzt_ddcmqbkzhfdy = getData("pdzt_ddcmqbkzhfdy");
    double value_pdzt_rym = getData("pdzt_rym");

    // 能力评估判断
    if (value_xt_dpgxzhzz <= 255 && value_xt_dpgxzhzz >= 0) {
        m_aAbility[INDEX_ABILITY_GD] = 0;
    } else {
        m_aAbility[INDEX_ABILITY_GD] = 1;
        CNT_ABILITY_GD++;
    }
    if (value_xt_dphxclj2 <= 255 && value_xt_dphxclj2 >= 0) {
        m_aAbility[INDEX_ABILITY_YY] = 0;
        m_aAbility[INDEX_ABILITY_YY] = 0;
        m_aAbility[INDEX_ABILITY_SP] = 0;
        m_aAbility[INDEX_ABILITY_ZX] = 0;
    } else {
        m_aAbility[INDEX_ABILITY_YY] = 1;
        CNT_ABILITY_XT++;
        m_aAbility[INDEX_ABILITY_YY] = 1;
        CNT_ABILITY_YY++;
        m_aAbility[INDEX_ABILITY_SP] = 1;
        CNT_ABILITY_SP++;
        m_aAbility[INDEX_ABILITY_ZX] = 1;
        CNT_ABILITY_ZX++;
    }
    if (value_xt_dphxclj1 <= 255 && value_xt_dphxclj1 >= 0) {
        m_aAbility[INDEX_ABILITY_XT] = 0;
        m_aAbility[INDEX_ABILITY_YY] = 0;
        m_aAbility[INDEX_ABILITY_SP] = 0;
        m_aAbility[INDEX_ABILITY_ZX] = 0;
    } else {
        m_aAbility[INDEX_ABILITY_YY] = 1;
        CNT_ABILITY_XT++;
        m_aAbility[INDEX_ABILITY_YY] = 1;
        CNT_ABILITY_YY++;
        m_aAbility[INDEX_ABILITY_SP] = 1;
        CNT_ABILITY_SP++;
        m_aAbility[INDEX_ABILITY_ZX] = 1;
        CNT_ABILITY_ZX++;
    }
    if (value_pdzt_wtwdythsb == 1) {
        m_aAbility[INDEX_ABILITY_WX] = 1;
        CNT_ABILITY_WX++;
    }
    if (value_pdzt_sssssb == 1) {
        m_aAbility[INDEX_ABILITY_XT] = 1;
        CNT_ABILITY_XT++;
    }
    if (value_zjzt_dgnfxp == 1) {
        m_aAbility[INDEX_ABILITY_ZX] = 1;
        CNT_ABILITY_ZX++;
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_JS++;
    }

    if (value_zjzt_yjxkmb == 1) {
        m_aAbility[INDEX_ABILITY_YB] = 1;
        CNT_ABILITY_YB++;
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_JS++;
    }

    if (value_zjzt_xcczmb == 1) {
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_JS++;
    }

    if (value_xt_czzczmb <= 255 && value_xt_czzczmb >= 0) {
        m_aAbility[INDEX_ABILITY_LJ] = 0;
        m_aAbility[INDEX_ABILITY_GR] = 0;
    } else {
        m_aAbility[INDEX_ABILITY_LJ] = 1;
        CNT_ABILITY_LJ++;
        m_aAbility[INDEX_ABILITY_GR] = 1;
        CNT_ABILITY_GR++;
    }
    if (value_xt_psczt <= 255 && value_xt_psczt >= 0) {
        m_aAbility[INDEX_ABILITY_SD] = 0;
        m_aAbility[INDEX_ABILITY_FS] = 0;
    } else {
        m_aAbility[INDEX_ABILITY_SD] = 1;
        CNT_ABILITY_SD++;
        m_aAbility[INDEX_ABILITY_FS] = 1;
        CNT_ABILITY_FS++;
    }
    if (value_xt_tyczmb2 <= 255 && value_xt_tyczmb2 >= 0) {
        m_aAbility[INDEX_ABILITY_CK] = 0;
        m_aAbility[INDEX_ABILITY_XT] = 0;
    } else {
        m_aAbility[INDEX_ABILITY_CK] = 1;
        CNT_ABILITY_CK++;
        m_aAbility[INDEX_ABILITY_XT] = 1;
        CNT_ABILITY_XT++;
    }
    if (value_gzts_djbjq == 1) {
        m_aAbility[INDEX_ABILITY_SF] = 1;
        CNT_ABILITY_SF++;
    }
    if (value_gzts_sfxt == 1) {
        m_aAbility[INDEX_ABILITY_SF] = 1;
        CNT_ABILITY_SF++;
    }
    if (value_pdzt_fzjszz == 1) {
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_JS++;
    }
    if (value_yzyczt_fdj == 1 || value_ybyczt_fdj == 1 || value_zt_zpdcf == 1 || value_zt_ypdcf == 1 || value_zt_gycgq == 1) {
        m_aAbility[INDEX_ABILITY_XH] = 1;
        CNT_ABILITY_XH++;
    }
    if (value_zt_fdj != 0 || value_gzgj_fdj == 1) {
        m_aAbility[INDEX_ABILITY_XH] = 1;
        CNT_ABILITY_XH++;
    }
    if (value_djzt_zqd != 0 || value_djzt_yqd != 0) {
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_ZX++;
    }
    if (value_zt_cdybdj != 0) {
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_ZX++;
    }
    if (value_zydbj_cz == 1 || value_dbj_rhyy == 1 || value_bj_bsxywg == 1) {
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_ZX++;
    }
    if (value_csgz_sbdj == 1 || value_dlgz_sbdjrz == 1 || value_qdygz_sbdjmx == 1 || value_gwgz_sbdj == 1 || value_gdygz_sbdjmx == 1) {
        m_aAbility[INDEX_ABILITY_XH] = 1;
        CNT_ABILITY_XH++;
    }
    if (value_xbqsgz_zfsdj == 1 || value_csgz_zfsdj == 1 || value_dlgz_zfsdjrz == 1 || value_xbqsgz_yfsdj == 1 || value_csgz_yfsdj == 1 || value_dlgz_yfsdjrz == 1) {
        m_aAbility[INDEX_ABILITY_XH] = 1;
        CNT_ABILITY_XH++;
    }
    if (value_xbqsgz_zccdj == 1 || value_csgz_zccdj == 1 || value_dlgz_zccdjrz == 1 || value_xbqsgz_yccdj == 1 || value_csgz_yccdj == 1 || value_dlgz_yccdjrz == 1) {
        m_aAbility[INDEX_ABILITY_XH] = 1;
        CNT_ABILITY_XH++;
    }
    if (value_gw_xgdj == 1) {
        m_aAbility[INDEX_ABILITY_JS] = 1;
        CNT_ABILITY_JS++;
    }
    if (value_djzt_zdyb != 0) {
        m_aAbility[INDEX_ABILITY_ZD] = 1;
        CNT_ABILITY_ZD++;
    }
    if (value_zt_dlcmhtcq3 == 1 || value_zt_dlcmhtcq2 == 1 || value_zt_dlcmhtcq1 == 1) {
        m_aAbility[INDEX_ABILITY_YB] = 1;
        CNT_ABILITY_YB++;
    }

    if (value_pdzt_CFkzx1 == 1 || value_pdzt_CFkzx2 == 1 || value_pdzt_ddcmqbkzhfdy == 1) {
        m_aAbility[INDEX_ABILITY_FS] = 1;
        CNT_ABILITY_FS++;
    }

    if (value_pdzt_rym == 1) {
        m_aAbility[INDEX_ABILITY_GR] = 1;
        CNT_ABILITY_GR++;
    }
    CNT_ABILITY_JD = CNT_ABILITY_XH + CNT_ABILITY_JS + CNT_ABILITY_ZD + CNT_ABILITY_ZX;
    if (CNT_ABILITY_JD > 5 && CNT_ABILITY_JD < 10) {
        m_aAbility[INDEX_ABILITY_JD] = 80;
    }
    if (CNT_ABILITY_JD > 10 && CNT_ABILITY_JD <= 15) {
        m_aAbility[INDEX_ABILITY_JD] = 60;
    }
    if (CNT_ABILITY_JD > 15 && CNT_ABILITY_JD <= 20) {
        m_aAbility[INDEX_ABILITY_JD] = 40;
    }
    if (CNT_ABILITY_JD > 20 && CNT_ABILITY_JD <= 25) {
        m_aAbility[INDEX_STATUS_DLW] = 20;
    }
    CNT_ABILITY_FH = CNT_ABILITY_GJ + CNT_ABILITY_SF + CNT_ABILITY_GR + CNT_ABILITY_SB + CNT_ABILITY_LJ + CNT_ABILITY_YB;
    if (CNT_ABILITY_FH > 5 && CNT_ABILITY_FH < 10) {
        m_aAbility[INDEX_ABILITY_FH] = 80;
    }
    if (CNT_ABILITY_FH > 10 && CNT_ABILITY_FH <= 15) {
        m_aAbility[INDEX_ABILITY_FH] = 60;
    }
    if (CNT_ABILITY_FH > 15 && CNT_ABILITY_FH <= 20) {
        m_aAbility[INDEX_ABILITY_FH] = 40;
    }
    if (CNT_ABILITY_FH > 20 && CNT_ABILITY_FH <= 25) {
        m_aAbility[INDEX_ABILITY_FH] = 20;
    }
    CNT_ABILITY_GZ = CNT_ABILITY_LD + CNT_ABILITY_ZS + CNT_ABILITY_CJ + CNT_ABILITY_BG + CNT_ABILITY_HW + CNT_ABILITY_GD;
    if (CNT_ABILITY_GZ > 5 && CNT_ABILITY_GZ < 10) {
        m_aAbility[INDEX_ABILITY_GZ] = 80;
    }
    if (CNT_ABILITY_GZ > 10 && CNT_ABILITY_GZ <= 15) {
        m_aAbility[INDEX_ABILITY_GZ] = 60;
    }
    if (CNT_ABILITY_GZ > 15 && CNT_ABILITY_GZ <= 20) {
        m_aAbility[INDEX_ABILITY_GZ] = 40;
    }
    if (CNT_ABILITY_GZ > 20 && CNT_ABILITY_GZ <= 25) {
        m_aAbility[INDEX_ABILITY_GZ] = 20;
    }
    CNT_ABILITY_XK = CNT_ABILITY_YY + CNT_ABILITY_SP + CNT_ABILITY_BW + CNT_ABILITY_WX + CNT_ABILITY_XT + CNT_ABILITY_CK;
    if (CNT_ABILITY_XK > 5 && CNT_ABILITY_XK < 10) {
        m_aAbility[INDEX_ABILITY_XK] = 80;
    }
    if (CNT_ABILITY_XK > 10 && CNT_ABILITY_XK <= 15) {
        m_aAbility[INDEX_ABILITY_XK] = 60;
    }
    if (CNT_ABILITY_XK > 15 && CNT_ABILITY_XK <= 20) {
        m_aAbility[INDEX_ABILITY_XK] = 40;
    }
    if (CNT_ABILITY_XK > 20 && CNT_ABILITY_XK <= 25) {
        m_aAbility[INDEX_ABILITY_XK] = 20;
    }
    CNT_ABILITY_HL = CNT_ABILITY_GDA + CNT_ABILITY_SD + CNT_ABILITY_DL + CNT_ABILITY_FS + CNT_ABILITY_GM;
    if (CNT_ABILITY_HL > 5 && CNT_ABILITY_HL < 10) {
        m_aAbility[INDEX_ABILITY_HL] = 80;
    }
    if (CNT_ABILITY_HL > 10 && CNT_ABILITY_HL <= 15) {
        m_aAbility[INDEX_ABILITY_HL] = 60;
    }
    if (CNT_ABILITY_HL > 15 && CNT_ABILITY_HL <= 20) {
        m_aAbility[INDEX_ABILITY_HL] = 40;
    }
    if (CNT_ABILITY_HL > 20 && CNT_ABILITY_HL <= 25) {
        m_aAbility[INDEX_ABILITY_HL] = 20;
    }
}

void ModuleXK::updateStatus()
{
    int CNT_STATUS_RLW = 0;    // re li wang
    int CNT_STATUS_LTW = 0;    // liu ti wang
    int CNT_STATUS_NLW = 0;    // neng liang wang
    int CNT_STATUS_XXW = 0;    // xing xi wang
    int CNT_STATUS_DLW = 0;    // dian li wang
    int CNT_STATUS_JW = 0;     // jia wen
    int CNT_STATUS_HR = 0;     // huan re
    int CNT_STATUS_LQ = 0;     // leng que
    int CNT_STATUS_TH = 0;     // tui hua
    int CNT_STATUS_JPQ = 0;    // jin pai qi
    int CNT_STATUS_GYQ = 0;    // gao ya qi
    int CNT_STATUS_RY = 0;     // ran you
    int CNT_STATUS_JY = 0;     // ji you
    int CNT_STATUS_YYY = 0;    // ye ya you
    int CNT_STATUS_SC = 0;     // sheng cheng
    int CNT_STATUS_CD = 0;     // chuan di
    int CNT_STATUS_FZ = 0;     // fu zhai
    int CNT_STATUS_SH = 0;     // sun hao
    int CNT_STATUS_ZhuanD = 0; // zhuan dong
    int CNT_STATUS_ZenD = 0;   // zhen dong
    int CNT_STATUS_ZX = 0;     // zhong xian
    int CNT_STATUS_YTW = 0;    // yi tai wang
    int CNT_STATUS_GX = 0;     // guang xian
    int CNT_STATUS_ZZW = 0;    // zi zhu wang
    int CNT_STATUS_XTL = 0;    // xie tong lian
    int CNT_STATUS_CKL = 0;    // ce kong lian
    int CNT_STATUS_GY = 0;     // gao ya
    int CNT_STATUS_ZY = 0;     // zhong ya
    int CNT_STATUS_DY = 0;     // di ya
    int CNT_STATUS_BH = 0;     // bian hua
    int CNT_STATUS_CN = 0;     // chu neng

    double value_dyzt_dybh28Vc = getData("dyzt_dybh28Vc");
    double value_dlzt_dybh600Vc = getData("dlzt_dybh600Vc");
    double value_dlzt_dybh28Vc = getData("dlzt_dybh28Vc");
    double value_dyzt_zybh600Vc = getData("dyzt_zybh600Vc");
    double value_dyzt_zybh270Vc = getData("dyzt_zybh270Vc");
    double value_dlzt_zybh600Vc = getData("dlzt_zybh600Vc");
    double value_dlzt_zybh270Vc = getData("dlzt_zybh270Vc");
    double value_zt_fdj = getData("zt_fdj");
    double value_gzgj_fdj = getData("gzgj_fdj");
    double value_dbj_rhyy = getData("dbj_rhyy");
    double value_bj_bsxywg = getData("bj_bsxywg");
    double value_csgz_sbdj = getData("csgz_sbdj");
    double value_dlgz_sbdjrz = getData("dlgz_sbdjrz");
    double value_qdygz_sbdjmx = getData("qdygz_sbdjmx");
    double value_xbqsgz_zfsdj = getData("xbqsgz_zfsdj");
    double value_dlgz_zfsdjrz = getData("dlgz_zfsdjrz");
    double value_csgz_zccdj = getData("csgz_zccdj");
    double value_dlgz_zccdjrz = getData("value_dlgz_zccdjrz");
    double value_gw_xgdj = getData("gw_xgdj");
    double value_zt_cdybdj = getData("zt_cdybdj");
    double value_gwgz_sbdj = getData("gwgz_sbdj");
    double value_gdygz_sbdjmx = getData("gdygz_sbdjmx");
    double value_xbqsgz_yfsdj = getData("xbqsgz_yfsdj");
    double value_csgz_zfsdj = getData("csgz_zfsdj");
    double value_csgz_yfsdj = getData("csgz_yfsdj");
    double value_dlgz_yfsdjrz = getData("dlgz_yfsdjrz");
    double value_csgz_yccdj = getData("csgz_yccdj");
    double value_dlgz_yccdjrz = getData("dlgz_yccdjrz");
    if (value_zt_fdj != 0 || value_gzgj_fdj == 1) {
        m_aStatus[INDEX_STATUS_CN] = 1;
        CNT_STATUS_CN++;
    }
    if (value_zt_cdybdj != 0) {
        m_aStatus[INDEX_STATUS_YYY] = 1;
        CNT_STATUS_YYY++;
    }
    if (value_dbj_rhyy == 1) {
        m_aStatus[INDEX_STATUS_JY] = 1;
        CNT_STATUS_JY++;
    }
    if (value_bj_bsxywg == 1) {
        m_aStatus[INDEX_STATUS_HR] = 1;
        CNT_STATUS_HR++;
        m_aStatus[INDEX_STATUS_JY] = 1;
        CNT_STATUS_JY++;
    }
    if (value_csgz_sbdj == 1) {
        m_aStatus[INDEX_STATUS_ZhuanD] = 1;
        CNT_STATUS_ZhuanD++;
    }
    if (value_dlgz_sbdjrz == 1) {
        m_aStatus[INDEX_STATUS_GY] = 1;
        CNT_STATUS_GY++;
    }
    if (value_qdygz_sbdjmx == 1) {
        m_aStatus[INDEX_STATUS_GY] = 1;
        CNT_STATUS_GY++;
    }
    if (value_gwgz_sbdj == 1) {
        m_aStatus[INDEX_STATUS_HR] = 1;
        CNT_STATUS_HR++;
    }
    if (value_gdygz_sbdjmx == 1) {
        m_aStatus[INDEX_STATUS_GY] = 1;
        CNT_STATUS_GY++;
    }
    if (value_xbqsgz_zfsdj == 1 || value_xbqsgz_yfsdj == 1) {
        m_aStatus[INDEX_STATUS_LQ] = 1;
        CNT_STATUS_LQ++;
    }
    if (value_csgz_zfsdj == 1 || value_csgz_yfsdj == 1) {
        m_aStatus[INDEX_STATUS_LQ] = 1;
        CNT_STATUS_LQ++;
        m_aStatus[INDEX_STATUS_ZhuanD] = 1;
        CNT_STATUS_ZhuanD++;
    }
    if (value_dlgz_zfsdjrz == 1 || value_dlgz_yfsdjrz == 1) {
        m_aStatus[INDEX_STATUS_GY] = 1;
        CNT_STATUS_GY++;
        m_aStatus[INDEX_STATUS_LQ] = 1;
        CNT_STATUS_LQ++;
    }
    if (value_csgz_zccdj == 1 || value_csgz_yccdj == 1) {
        m_aStatus[INDEX_STATUS_ZhuanD] = 1;
        CNT_STATUS_ZhuanD++;
    }
    if (value_dlgz_zccdjrz == 1 || value_dlgz_yccdjrz == 1) {
        m_aStatus[INDEX_STATUS_GY] = 1;
        CNT_STATUS_GY++;
    }
    if (value_gw_xgdj == 1) {
        m_aStatus[INDEX_STATUS_HR] = 1;
        CNT_STATUS_HR++;
    }
    if (value_dyzt_dybh28Vc == 1 || value_dlzt_dybh600Vc == 1 || value_dlzt_dybh28Vc == 1) {
        m_aStatus[INDEX_STATUS_DY] = 1;
        CNT_STATUS_DY++;
    }
    if (value_dyzt_zybh600Vc == 1 || value_dyzt_zybh270Vc == 1 || value_dlzt_zybh600Vc == 1 || value_dlzt_zybh270Vc == 1) {
        m_aStatus[INDEX_STATUS_ZY] = 1;
        CNT_STATUS_ZY++;
    }
    CNT_STATUS_RLW = CNT_STATUS_JW + CNT_STATUS_HR + CNT_STATUS_LQ + CNT_STATUS_TH;
    if (CNT_STATUS_RLW > 5 && CNT_STATUS_RLW < 10) {
        m_aStatus[INDEX_STATUS_RLW] = 80;
    }
    if (CNT_STATUS_RLW > 10 && CNT_STATUS_RLW <= 15) {
        m_aStatus[INDEX_STATUS_RLW] = 60;
    }
    if (CNT_STATUS_RLW > 15 && CNT_STATUS_RLW <= 20) {
        m_aStatus[INDEX_STATUS_LTW] = 40;
    }
    if (CNT_STATUS_RLW > 20 && CNT_STATUS_RLW <= 25) {
        m_aStatus[INDEX_STATUS_LTW] = 20;
    }
    CNT_STATUS_LTW = CNT_STATUS_JPQ + CNT_STATUS_GYQ + CNT_STATUS_RY + CNT_STATUS_JY + CNT_STATUS_YYY;
    if (CNT_STATUS_LTW > 5 && CNT_STATUS_LTW < 10) {
        m_aStatus[INDEX_STATUS_LTW] = 80;
    }
    if (CNT_STATUS_LTW > 10 && CNT_STATUS_LTW <= 15) {
        m_aStatus[INDEX_STATUS_LTW] = 60;
    }
    if (CNT_STATUS_LTW > 15 && CNT_STATUS_LTW <= 20) {
        m_aStatus[INDEX_STATUS_LTW] = 40;
    }
    if (CNT_STATUS_LTW > 20 && CNT_STATUS_LTW <= 25) {
        m_aStatus[INDEX_STATUS_LTW] = 20;
    }

    CNT_STATUS_NLW = CNT_STATUS_SC + CNT_STATUS_CD + CNT_STATUS_FZ + CNT_STATUS_SH + CNT_STATUS_ZhuanD + CNT_STATUS_ZenD;
    if (CNT_STATUS_NLW > 5 && CNT_STATUS_NLW < 10) {
        m_aStatus[INDEX_STATUS_NLW] = 80;
    }
    if (CNT_STATUS_NLW > 10 && CNT_STATUS_NLW <= 15) {
        m_aStatus[INDEX_STATUS_NLW] = 60;
    }
    if (CNT_STATUS_NLW > 15 && CNT_STATUS_NLW <= 20) {
        m_aStatus[INDEX_STATUS_NLW] = 40;
    }
    if (CNT_STATUS_NLW > 20 && CNT_STATUS_NLW <= 25) {
        m_aStatus[INDEX_STATUS_NLW] = 20;
    }
    CNT_STATUS_XXW = CNT_STATUS_ZX + CNT_STATUS_YTW + CNT_STATUS_GX + CNT_STATUS_ZZW + CNT_STATUS_XTL + CNT_STATUS_CKL;
    if (CNT_STATUS_XXW > 5 && CNT_STATUS_XXW < 10) {
        m_aStatus[INDEX_STATUS_XXW] = 80;
    }
    if (CNT_STATUS_XXW > 10 && CNT_STATUS_XXW <= 15) {
        m_aStatus[INDEX_STATUS_XXW] = 60;
    }
    if (CNT_STATUS_XXW > 15 && CNT_STATUS_XXW <= 20) {
        m_aStatus[INDEX_STATUS_XXW] = 40;
    }
    if (CNT_STATUS_XXW > 20 && CNT_STATUS_XXW <= 25) {
        m_aStatus[INDEX_STATUS_XXW] = 20;
    }

    CNT_STATUS_DLW = CNT_STATUS_GY + CNT_STATUS_ZY + CNT_STATUS_DY + CNT_STATUS_BH + CNT_STATUS_CN;
    if (CNT_STATUS_DLW > 5 && CNT_STATUS_DLW < 10) {
        m_aStatus[INDEX_STATUS_DLW] = 80;
    }
    if (CNT_STATUS_DLW > 10 && CNT_STATUS_DLW <= 15) {
        m_aStatus[INDEX_STATUS_DLW] = 60;
    }
    if (CNT_STATUS_DLW > 15 && CNT_STATUS_DLW <= 20) {
        m_aStatus[INDEX_STATUS_DLW] = 40;
    }
    if (CNT_STATUS_DLW > 20 && CNT_STATUS_DLW <= 25) {
        m_aStatus[INDEX_STATUS_DLW] = 20;
    }
}

void ModuleXK::updateStatusAssessment()
{
    m_aStatusAssessment[INDEX_STATUS_ASSESSMENT_JK] = (m_aStatus[INDEX_STATUS_DLW] + m_aStatus[INDEX_STATUS_XXW] +
                                                       m_aStatus[INDEX_STATUS_NLW] + m_aStatus[INDEX_STATUS_LTW] + m_aStatus[INDEX_STATUS_RLW] +
                                                       m_aAbility[INDEX_ABILITY_HL] + m_aAbility[INDEX_ABILITY_FH] + m_aAbility[INDEX_ABILITY_JD] +
                                                       m_aAbility[INDEX_ABILITY_GZ] + m_aAbility[INDEX_ABILITY_XK]) /
                                                      10;
}

void ModuleXK::updateSelfchkResult()
{
    // m_aSelfchkResult[INDEX_STATUS_ASSESSMENT_JK] = value;
}

void ModuleXK::sendAbility()
{
    unsigned int au32Data[INDEX_ABILITY_NUMBERS];

    printf("%s:\n", __func__);
    for (int i = 0; i < INDEX_ABILITY_NUMBERS; i++) {
        printf("%f ", m_aAbility[i]);
        au32Data[i] = (unsigned int)(m_aAbility[i] / 0.01);
    }
    printf("\n");

    *((uint64_t *)&m_au8Buffer[0]) = PUBADDR_ABILITY;
    *((int *)&m_au8Buffer[8]) = sizeof(unsigned int) * INDEX_ABILITY_NUMBERS;
    memcpy(&m_au8Buffer[12], au32Data, sizeof(unsigned int) * INDEX_ABILITY_NUMBERS);

    m_pPush->send(m_au8Buffer, sizeof(unsigned int) * INDEX_ABILITY_NUMBERS + 12);
}

void ModuleXK::sendStatus()
{
    unsigned int au32Data[INDEX_STATUS_NUMBERS];

    printf("%s:\n", __func__);
    for (int i = 0; i < INDEX_STATUS_NUMBERS; i++) {
        printf("%f ", m_aAbility[i]);
        au32Data[i] = (unsigned int)(m_aStatus[i] / 0.01);
    }
    printf("\n");

    *((uint64_t *)&m_au8Buffer[0]) = PUBADDR_STATUS;
    *((int *)&m_au8Buffer[8]) = sizeof(unsigned int) * INDEX_STATUS_NUMBERS;
    memcpy(&m_au8Buffer[12], au32Data, sizeof(unsigned int) * INDEX_STATUS_NUMBERS);

    m_pPush->send(m_au8Buffer, sizeof(unsigned int) * INDEX_STATUS_NUMBERS + 12);
}

void ModuleXK::sendStatusAssessment()
{
    unsigned int au32Data[INDEX_STATUS_ASSESSMENT_NUMBERS];

    printf("%s:\n", __func__);
    for (int i = 0; i < INDEX_STATUS_ASSESSMENT_NUMBERS; i++) {
        printf("%f ", m_aAbility[i]);
        au32Data[i] = (unsigned int)(m_aStatusAssessment[i] / 0.01);
    }
    printf("\n");

    *((uint64_t *)&m_au8Buffer[0]) = PUBADDR_STATUS_ASSESSMENT;
    *((int *)&m_au8Buffer[8]) = sizeof(unsigned int) * INDEX_STATUS_ASSESSMENT_NUMBERS;
    memcpy(&m_au8Buffer[12], au32Data, sizeof(unsigned int) * INDEX_STATUS_ASSESSMENT_NUMBERS);

    m_pPush->send(m_au8Buffer, sizeof(unsigned int) * INDEX_STATUS_ASSESSMENT_NUMBERS + 12);

    g_nHealthStatus = au32Data[INDEX_STATUS_ASSESSMENT_JK];
}

void ModuleXK::sendSelfchkResult()
{
    unsigned int au32Data[INDEX_SELFCHK_RESULT_NUMBERS];

    for (int i = 0; i < INDEX_SELFCHK_RESULT_NUMBERS; i++) {
        au32Data[i] = (unsigned int)(m_aSelfchkResult[i] / 0.01);
    }

    *((uint64_t *)&m_au8Buffer[0]) = PUBADDR_SELFCHK_RESULT;
    *((int *)&m_au8Buffer[8]) = sizeof(unsigned int) * INDEX_SELFCHK_RESULT_NUMBERS;
    memcpy(&m_au8Buffer[12], au32Data, sizeof(unsigned int) * INDEX_SELFCHK_RESULT_NUMBERS);

    m_pPush->send(m_au8Buffer, sizeof(unsigned int) * INDEX_SELFCHK_RESULT_NUMBERS + 12);
}

void ModuleXK::calcInstance()
{
    if ((!m_pPush) && m_pContext) {
        m_pPush = new QZmqPush(m_pContext);
        m_pPush->connect("ipc://compphm_pull");
    }

    updateAbility();
    updateStatus();
    updateStatusAssessment();
    updateSelfchkResult();

    // pub data
    sendAbility();
    sendStatus();
    sendStatusAssessment();
    sendSelfchkResult();

    float value_test = getLittleFloat("zs_fadongji");
    printf("XK: zs_fadongji = %lf\n", value_test);
    value_test = getLittleFloat("xt_BINDA_PT");
    printf("XK: xt_BINDA_PT = %lf\n", value_test);
#if 0
    {
        STRU_ERROR_INFO data = {0};
        data.u4VechileId = 9;
        data.u4IDSubSys = 2;
        data.u8IDParts = 1;
        data.u4PositionMaintance = 4;
        data.u4LevelWarning = 3;
        data.u8ModeError = 0x91;
        data.u8IDDescription = 1;
        data.u4IDSource = 1;
        data.u4CodeType = 1;

        // 生成故障信息，通过结构体赋值
        createErrorInfo(data);
        printf("ModuleXK: send error data\n");
    }

    {
        STRU_MAINTANENCE_INFO data = {0};
        data.u4VechileId = 9;
        data.u4IDSubSys = 4;
        data.u8IDParts = 1;
        data.u4PositionMaintance = 2;
        data.u4LevelWarning = 2;
        // data.u8ModeError = 0x01;
        data.u8IDDescription = 1;
        // data.u4IDSource = 1;
        data.u4CodeType = 2;

        // 生成保养信息，通过结构体赋值
        createMaintenanceInfo(data);
        printf("ModuleXK: send maintanence data\n");
    }
    {
        STRU_MAINTANENCE_INFO data = {0};
        data.u4VechileId = 9;
        data.u4IDSubSys = 4;
        data.u8IDParts = 2;
        data.u4PositionMaintance = 2;
        data.u4LevelWarning = 2;
        // data.u8ModeError = 0x01;
        data.u8IDDescription = 0x1f;
        // data.u4IDSource = 1;
        data.u4CodeType = 2;

        // 生成保养信息，通过结构体赋值
        createMaintenanceInfo(data);
        printf("ModuleXK: send maintanence data\n");
    }
#endif
}
