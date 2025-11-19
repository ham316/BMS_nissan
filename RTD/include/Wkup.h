/*
*   (c) Copyright 2022 NXP
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms.  By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms.  If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
*
*   THIS SOFTWARE IS PROVIDED BY NXP "AS IS" AND ANY EXPRESSED OR
*   IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
*   OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
*   IN NO EVENT SHALL NXP OR ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
*   INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
*   (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
*   SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
*   HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
*   STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
*   IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
*   THE POSSIBILITY OF SUCH DAMAGE.
*
*   This file contains sample code only. It is not part of the production code deliverables.
*/

#ifndef WKUP_H_
#define WKUP_H_

#include "Std_Types.h"


/*
 * Wake up include S32K3X4 WB(White Board) and S32K3X4 EVB
 * 1: enable S32K344 EVB board wakeup.
 * 0: enable S32K344 WB board wakeup.
 * */
#define S32K344_EVB_WKUP_ENABLE		(0U)

/* Wake up include normal and fast
 * 1: enable fast wake up
 * 0: enable normal wake up */
#define WKUP_USE_FAST      		(0U)

/* RTC clock is SIRC 32K; API Compare Value = Xms * 32 */
#define RTC_API_TIME	(160000U) /* API Compare Value = 5000ms * 32 = 160000 */
/* API Compare Value = 1sec = 35000 */


/*!
 * @brief Set wakeup configuration according to requirement.
 *
 * This function sets system to target wakeup configuration; It sets the
 * wakeup modules registers for wakeup reqirement change.
 *
 * @return void
 *
 */
extern void Wkup_Config(void);
extern void Wkup_Time_write(uint32 wSleepTime);
/*!
 * @brief Set clock and other modules configuration before entering standby.
 *
 * This function sets system to target wakeup configuration; It sets the
 * clock, wakeup, and other modules registers for wakeup reqirement change.
 *
 * @return void
 *
 */
extern void Wkup_EnterStandby(void);

#endif /* WKUP_H_ */
