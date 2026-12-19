/*!---------------------------------------------------------------------
  @file           RTESys_Spinlock.c
  @author         JoergM
  @brief          RunTime: Spinlock C Routines
  @see            

\if EMIT_LICENCE

    ========== licence begin  GPL
    Copyright (c) 2001-2005 SAP AG

    This program is free software; you can redistribute it and/or
    modify it under the terms of the GNU General Public License
    as published by the Free Software Foundation; either version 2
    of the License, or (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
    ========== licence end



\endif
---------------------------------------------------------------------*/




/*===========================================================================*
 *  INCLUDES                                                                 *
 *===========================================================================*/

#if defined(_REENTRANT)

/*
  Plattform specific header file for 'sched_yield()' call
 */
#if defined(OSF1)
#define _XOPEN_SOURCE_EXTENDED
#define _POSIX_C_SOURCE 199506L
#include <pthread.h>
#endif /* OSF1 */

#if defined(AIX) || defined(HPUX) || defined(NMP) || defined(LINUX)
#include <sched.h>
#endif

#if defined(SUN)
#include <unistd.h>
#endif

#endif /*_REENTRANT*/

#include "RunTime/System/RTESys_Spinlock.h"
#include "RunTime/System/RTESys_SystemInfo.h"

#if defined(WIN32)
#  include <windows.h>
#endif /* WIN32 */

#include "RunTime/System/RTESys_AtomicOperation.h"

#if defined(KERNEL_LZU)
#include "RunTime/Tasking/RTETask_Yield.h" /*nocheck*/
#endif /* KERNEL_LZU */

/*===========================================================================*
 *  DEFINES                                                                  *
 *===========================================================================*/

#define MULTI_PROCESS_HOT_LOCK_LOOP_COUNT 30000

/*===========================================================================*
 *  MACROS                                                                   *
 *===========================================================================*/



/*===========================================================================*
 *  STRUCTURES, TYPES, UNIONS ...                                            *
 *===========================================================================*/

static SAPDB_Int4 LockLoopCount = MULTI_PROCESS_HOT_LOCK_LOOP_COUNT;

/*===========================================================================*
 *  STATIC/INLINE FUNCTION PROTOTYPES                                        *
 *===========================================================================*/

/*===========================================================================*
 *  METHODS                                                                  *
 *===========================================================================*/

#if defined(LINUX) && defined(X86_64)
/*OpenMaxDB: x86_64 spinlocks via gcc atomic builtins (the original
  RTESys_Spinlock.s was not part of the open source drop).
  Semantics: RTESys_CTestAndLock returns true if the lock WAS ALREADY set
  (acquire failed), false on successful acquire - same as the .s versions. */
bool RTESys_CTestAndLock( RTE_Lock * lock )
{
    /* true = lock was ALREADY set (acquire failed); LOCKED=1, UNLOCKED=0 */
    return ! __sync_bool_compare_and_swap((SAPDB_Int4*)lock, 0, 1);
}

void RTESys_CUnlock( RTE_Lock * lock )
{
    __sync_lock_release((SAPDB_Int4*)lock);
}
#endif /* LINUX && X86_64*/

/* If it would not be a routine, the compilers optimizer would have a chance to garble the coding... */
#if defined(HPUX) && !defined(HP_IA64)
/*HPUX && HP_IA64*/ void RTESys_CUnlock(RTE_Lock *lock_) 
/*HPUX && HP_IA64*/ {
/*HPUX && HP_IA64*/     *RTESys_CachelineAddress(lock_) = 1;
/*HPUX && HP_IA64*/ }
#endif

#if defined(LINUX) && defined(S390X)
/*LINUX && S390X*/  bool RTESys_CTestAndLock( RTE_Lock * lock )
/*LINUX && S390X*/ {
/*LINUX && S390X*/  unsigned int result, reg;
/*LINUX && S390X*/  __asm__ __volatile("    slr   %0,%0\n" \
/*LINUX && S390X*/             "    basr  %1,0\n" \
/*LINUX && S390X*/             "0:  cs    %0,%1,0(%2)" \
/*LINUX && S390X*/             : "=&d" (result), "=&d" (reg) \
/*LINUX && S390X*/             : "a" (&lock->lock) : "cc", "memory" );
/*LINUX && S390X*/  return !result;
/*LINUX && S390X*/    //return spin_trylock(lock);
/*LINUX && S390X*/ }
/*LINUX && S390X*/
/*LINUX && S390X*/  void  RTESys_CUnlock( RTE_Lock * lock )
/*LINUX && S390X*/ {
/*LINUX && S390X*/  __asm__ __volatile("    xc 0(4,%0),0(%0)\n" \
/*LINUX && S390X*/                         "    bcr 15,0" \
/*LINUX && S390X*/             : : "a" (&lock->lock) : "memory", "cc" );
/*LINUX && S390X*/    //spin_unlock(lock);
/*LINUX && S390X*/ }
#endif /* LINUX && S390X*/

#if defined(LINUX) && defined(SDBonPPC64)
/*LINUX && SDBonPPC64*/  bool RTESys_CTestAndLock( RTE_Lock * lock )
/*LINUX && SDBonPPC64*/ {
/*LINUX && SDBonPPC64*/  unsigned int result;
/*LINUX && SDBonPPC64*/  __asm__ __volatile__ ("0:       lwarx   %0,0,%1\n"
/*LINUX && SDBonPPC64*/                        "         cmpwi   0,%0,0\n"
/*LINUX && SDBonPPC64*/                        "         bne     1f\n"
/*LINUX && SDBonPPC64*/                        "         stwcx.  %2,0,%1\n"
/*LINUX && SDBonPPC64*/                        "         bne-    0b\n"
/*LINUX && SDBonPPC64*/                        "         isync\n"
/*LINUX && SDBonPPC64*/                        "1:"      : "=&r" (result)
/*LINUX && SDBonPPC64*/                                 : "r" (lock), "r" (1)
/*LINUX && SDBonPPC64*/                                 : "cr0", "memory");
/*LINUX && SDBonPPC64*/ return result;
/*LINUX && SDBonPPC64*/ }
/*LINUX && SDBonPPC64*/
/*LINUX && SDBonPPC64*/  void  RTESys_CUnlock( RTE_Lock * lock )
/*LINUX && SDBonPPC64*/ {
/*LINUX && SDBonPPC64*/  __asm__ __volatile__("sync     ": : :"memory");
/*LINUX && SDBonPPC64*/    *lock[0] = 0;
/*LINUX && SDBonPPC64*/ }
#endif /* LINUX && SDBonPPC64*/


#if defined(LINUX) && defined(I386)
/*LINUX && I386*/ unsigned char RTESys_i386CPUType     = 0;
/*LINUX && I386*/ int           RTESys_i386FeaturesEDX = 0;
/*LINUX && I386*/ 
/*LINUX && I386*/ static char RTESys_i386VendorID[]    = "------------";
/*LINUX && I386*/ static int  RTESys_i386CPUSignature  = 0;
/*LINUX && I386*/ 
/*LINUX && I386*/ /*LINUX && I386*/ void _GetCPUType (void)
/*LINUX && I386*/ {
/*LINUX && I386*/ /* Execute CPUID instruction to determine vendor, family,  */
/*LINUX && I386*/ /* model, stepping and features. For the purpose of this   */
/*LINUX && I386*/ /* code, only the initial set of CPUID information is      */
/*LINUX && I386*/ /* saved.                                                  */
/*LINUX && I386*/     int _eax, _ebx, _ecx, _edx, cputype;
/*LINUX && I386*/     int *p;
/*LINUX && I386*/ 
/*LINUX && I386*/     asm volatile (
/*LINUX && I386*/         "push   %%ebx\n\t"
/*LINUX && I386*/         "push   %%ecx\n\t"
/*LINUX && I386*/         "push   %%edx\n\t"
/*LINUX && I386*/         "cpuid\n\t"
/*LINUX && I386*/         "mov %%ebx,%1\n\t"
/*LINUX && I386*/         "mov %%ecx,%2\n\t"
/*LINUX && I386*/         "mov %%edx,%3\n\t"
/*LINUX && I386*/         "pop    %%edx\n\t"
/*LINUX && I386*/         "pop    %%ecx\n\t"
/*LINUX && I386*/         "pop    %%ebx\n\t"
/*LINUX && I386*/          :
/*LINUX && I386*/         "=a" (_eax),
/*LINUX && I386*/          "=m" (_ebx),
/*LINUX && I386*/          "=m" (_ecx),
/*LINUX && I386*/          "=m" (_edx)
/*LINUX && I386*/         :
/*LINUX && I386*/         "0" (0)
/*LINUX && I386*/         );
/*LINUX && I386*/ 
/*LINUX && I386*/     p = (int*) RTESys_i386VendorID;
/*LINUX && I386*/     *p++ = _ebx;
/*LINUX && I386*/     *p++ = _edx;
/*LINUX && I386*/     *p++ = _ecx;
/*LINUX && I386*/ 
/*LINUX && I386*/     if (_eax == 1)
/*LINUX && I386*/     {
/*LINUX && I386*/         asm (
/*LINUX && I386*/         "push   %%ebx\n\t"
/*LINUX && I386*/         "push   %%ecx\n\t"
/*LINUX && I386*/         "push   %%edx\n\t"
/*LINUX && I386*/         "cpuid\n\t"
/*LINUX && I386*/         "mov    %%eax,%0\n\t"
/*LINUX && I386*/         "mov    %%edx,%1\n\t"
/*LINUX && I386*/         "shrl   $8,%%eax         # isolate family\n\t"
/*LINUX && I386*/         "and    $0x0f,%%eax\n\t"
/*LINUX && I386*/         "mov    %%al,%2 # set RTESys_CPUType with family\n\t"
/*LINUX && I386*/         "pop    %%edx\n\t"
/*LINUX && I386*/         "pop    %%ecx\n\t"
/*LINUX && I386*/         "pop    %%ebx\n\t"
/*LINUX && I386*/         :
/*LINUX && I386*/         "=m" (_eax),
/*LINUX && I386*/         "=m" (_edx),
/*LINUX && I386*/         "=m" (cputype)
/*LINUX && I386*/         :
/*LINUX && I386*/         "a" (1)
/*LINUX && I386*/         );
/*LINUX && I386*/ 
/*LINUX && I386*/         RTESys_i386CPUType      = cputype;
/*LINUX && I386*/         RTESys_i386CPUSignature = _eax;
/*LINUX && I386*/         RTESys_i386FeaturesEDX  = _edx;
/*LINUX && I386*/     }
/*LINUX && I386*/ }
/*LINUX && I386*/ 
/*LINUX && I386*/ SAPDB_Bool RTESys_CTestAndLock( RTE_Lock * lock )
/*LINUX && I386*/ {
/*LINUX && I386*/     int oldval;
/*LINUX && I386*/ 
/*LINUX && I386*/     asm volatile (
/*LINUX && I386*/         "movl    (%1), %%eax\n\t"
/*LINUX && I386*/         "movl    $1, %%ecx\n\t"
/*LINUX && I386*/         "1:\n\t"
/*LINUX && I386*/         "lock\n\t"
/*LINUX && I386*/         "cmpxchg %%ecx,(%%edx)\n\t"
/*LINUX && I386*/         "jne     1b\n\t"
/*LINUX && I386*/         : "=&a" (oldval)
/*LINUX && I386*/         : "d" (lock)
/*LINUX && I386*/         : "%ecx", "memory");
/*LINUX && I386*/     return oldval == 1;
/*LINUX && I386*/ }
/*LINUX && I386*/ 
/*LINUX && I386*/ void RTESys_CUnlock( RTE_Lock *lock )
/*LINUX && I386*/ {
/*LINUX && I386*/     if (RTESys_i386CPUType == 0)
/*LINUX && I386*/         _GetCPUType();
/*LINUX && I386*/ 
/*LINUX && I386*/     int cpuFeatures;
/*LINUX && I386*/     cpuFeatures = RTESys_i386FeaturesEDX;
/*LINUX && I386*/ 
/*LINUX && I386*/     asm volatile (
/*LINUX && I386*/         "mov     %1,%%eax\n\t"
/*LINUX && I386*/         "bt      $25,%%eax    # Feature Flags Bit 25 is SSE support\n\t"
/*LINUX && I386*/         "jc      3f           # jump if SSE is supported\n\t"
/*LINUX && I386*/         "#\n\t"
/*LINUX && I386*/         "# Cannot use memory barrier, fallback to lock cmpxchg\n\t"
/*LINUX && I386*/         "#\n\t"
/*LINUX && I386*/         "movl    %0, %%edx            # get the current lock value\n\t"
/*LINUX && I386*/         "xorl    %%ecx,%%ecx               # set the intended unlock value\n\t"
/*LINUX && I386*/         "2:\n\t"
/*LINUX && I386*/         "lock\n\t"
/*LINUX && I386*/         "cmpxchg %%ecx,(%%edx)\n\t"
/*LINUX && I386*/         "jne     2b                   # loop until no collision detected\n\t"
/*LINUX && I386*/         "jmp 4f\n\t"
/*LINUX && I386*/         "#\n\t"
/*LINUX && I386*/         "# Using write memory barrier \n\t"
/*LINUX && I386*/         "#\n\t"
/*LINUX && I386*/         "3:      sfence               # write memory barrier\n\t"
/*LINUX && I386*/         "movl    $0, (%0)              # set the intended lock value\n\t"
/*LINUX && I386*/         "4:\n\t"
/*LINUX && I386*/         :
/*LINUX && I386*/         : "r" (lock), "r" (cpuFeatures)
/*LINUX && I386*/         : "%eax", "%ecx", "%edx", "memory");
/*LINUX && I386*/ }
#endif

/*!--------------------------------------------------------------------
   @description    Lock a given spinlock


  On a Multiprocessor maschine the 'best' spinlock count is hard to describe...
  I use the static variable value currently, but there will be space for better ideas...
  The variable can be overridden any time using 'SetLockLoopCount'...
   @argument       lock [in] pointer to spinlock

 --------------------------------------------------------------------*/

void RTESys_Lock( RTE_Lock *lock )
{
    if ( RTESys_TestAndLock( lock ) )
    {
#if defined(WIN32) || defined(_REENTRANT)
        SAPDB_Int4 loop = RTESys_GetLockLoopCount();
        while ( loop-- > 0 )
        {
            if ( !RTESys_TestAndLock( lock ) )
            {
                return;
            }
        }
#endif /* WIN32 || _REENTRANT */
        do
        {
#ifdef KERNEL_LZU
            RTETask_Yield(false);          /* maybe in task group, stay locked to UKT... */
#else
            RTESys_GiveUpTimeSlice(); /* no task groups */
#endif
        } while ( RTESys_TestAndLock(lock) );
    }
}

/*!--------------------------------------------------------------------
  @brief    Set the loop count used for multi processor hot loops

  The caller must choose a intelligent way to find this parameter...
  The value is used in every RTESys_Lock() call, but only on multiprocessor maschines.
  On a single processor maschine , this call will always reset to zero.
  If negativ value is used, the RTESys_Lock() call will not use a hot loop....
  @param loopCount [in] number of hot loops before giving up time slice in RTESys_Lock() call

 --------------------------------------------------------------------*/

void RTESys_SetLockLoopCount(SAPDB_Int4 loopCount)
{
#if defined(WIN32) || defined(_REENTRANT)
    if ( RTESys_NumberOfCPU() <= 1 )
    {
        LockLoopCount = 0;
    }
    else
    {
        LockLoopCount = loopCount;
    }
#else
    LockLoopCount = 0; /* single threaded application always giveup timeslice immediatly */
#endif
}

/*!--------------------------------------------------------------------
  @brief    Test an lock with update of collision count and lock statistic

  @return true if lock was not acquiered, false if locked now
 --------------------------------------------------------------------*/
bool RTESys_TestAndLockWithStatistic( RTE_Lock * lock
                                     ,SAPDB_Int8 *pCollisions
                                     ,SAPDB_Int8 *pLocks )
{
    if ( RTESys_TestAndLock(lock) )
    {
#ifdef RTESYS_HAS_NATIVE_ATOMIC_OPERATION
        RTESys_AtomicModifyInt8(pCollisions, 1);
#else
        /* 
          We may loose some increments here, but we cannot use CompareAndExchange since it is
          implemented using exactly this spinlock code leading into endless recursive
          code...
         */
        SAPDB_Int8 collisionCount = RTESys_AtomicReadInt8(pCollisions);
        RTESys_AtomicWriteInt8(pCollisions, collisionCount+1);
#endif
        return true;
    }

    ++(*pLocks);
    return false;
}

/*!--------------------------------------------------------------------
  @brief    Get the loop count used for multi processor hot loops

  On a single process machine or if compiled without thread support always 0 is returned

  @return number of hot loops before giving up time slice in RTESys_Lock() call
 --------------------------------------------------------------------*/
SAPDB_Int4 RTESys_GetLockLoopCount()
{
#if defined(WIN32) || defined(_REENTRANT)
    static int everCalled = 0;
    if ( !everCalled )
    {
        if ( RTESys_NumberOfCPU() <= 1 )
        {
            LockLoopCount = 0;
        }
        everCalled = 1;
    }
#else
    LockLoopCount = 0; /* single threaded application always giveup timeslice immediatly */
#endif /* WIN32 || _REENTRANT */
    return LockLoopCount;
}
/*===========================================================================*
 *  END OF CODE                                                              *
 *===========================================================================*/
