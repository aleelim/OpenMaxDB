/*!---------------------------------------------------------------------
  @file           RTESys_MemoryBarrier.c
  @author         JoergM
  @brief          RunTime: Memory Barrier C Routines
  @see            

\if EMIT_LICENCE

    ========== licence begin  GPL
    Copyright (c) 2001-2004 SAP AG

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

#include "RunTime/System/RTESys_Spinlock.h"

/*===========================================================================*
 *  DEFINES                                                                  *
 *===========================================================================*/

/*===========================================================================*
 *  MACROS                                                                   *
 *===========================================================================*/

/*===========================================================================*
 *  STRUCTURES, TYPES, UNIONS ...                                            *
 *===========================================================================*/

/*===========================================================================*
 *  STATIC/INLINE FUNCTION PROTOTYPES                                        *
 *===========================================================================*/

/*===========================================================================*
 *  METHODS                                                                  *
 *===========================================================================*/

#if defined(LINUX) && defined(I386)

/*LINUX && I386*/ void RTESys_WriteMemoryBarrier (void)
/*LINUX && I386*/ {
/*LINUX && I386*/     if (RTESys_i386CPUType == 0)
/*LINUX && I386*/         _GetCPUType();
/*LINUX && I386*/ 
/*LINUX && I386*/     asm volatile (
/*LINUX && I386*/         "bt      $25,%0       # Feature Flags Bit 25 is SSE support\n\t"
/*LINUX && I386*/         "jc      0f           # jump if SSE is supported\n\t"
/*LINUX && I386*/         "lock\n\t"
/*LINUX && I386*/         "addl    $0,(%%esp)\n\t"
/*LINUX && I386*/         "jmp     1f\n\t"
/*LINUX && I386*/         "0:      sfence\n\t"
/*LINUX && I386*/         "1:"
/*LINUX && I386*/         :
/*LINUX && I386*/         : "r" (RTESys_i386FeaturesEDX)
/*LINUX && I386*/         : "memory");
/*LINUX && I386*/ }

/*LINUX && I386*/ void RTESys_ReadMemoryBarrier (void)
/*LINUX && I386*/ {
/*LINUX && I386*/     if (RTESys_i386CPUType == 0)
/*LINUX && I386*/         _GetCPUType();
/*LINUX && I386*/ 
/*LINUX && I386*/     asm volatile (
/*LINUX && I386*/         "bt      $26,%0       # Feature Flags Bit 25 is SSE support\n\t"
/*LINUX && I386*/         "jc      0f           # jump if SSE is supported\n\t"
/*LINUX && I386*/         "lock\n\t"
/*LINUX && I386*/         "addl    $0,(%%esp)\n\t"
/*LINUX && I386*/         "jmp     1f\n\t"
/*LINUX && I386*/         "0:      lfence\n\t"
/*LINUX && I386*/         "1:"
/*LINUX && I386*/         :
/*LINUX && I386*/         : "r" (RTESys_i386FeaturesEDX)
/*LINUX && I386*/         : "memory");
/*LINUX && I386*/ }

/*LINUX && I386*/ void RTESys_MemoryBarrier (void)
/*LINUX && I386*/ {
/*LINUX && I386*/     if (RTESys_i386CPUType == 0)
/*LINUX && I386*/         _GetCPUType();
/*LINUX && I386*/ 
/*LINUX && I386*/     asm volatile (
/*LINUX && I386*/         "bt      $26,%0       # Feature Flags Bit 25 is SSE support\n\t"
/*LINUX && I386*/         "jc      0f           # jump if SSE is supported\n\t"
/*LINUX && I386*/         "lock\n\t"
/*LINUX && I386*/         "addl    $0,(%%esp)\n\t"
/*LINUX && I386*/         "jmp     1f\n"
/*LINUX && I386*/         "0:      mfence\n"
/*LINUX && I386*/         "1:"
/*LINUX && I386*/         :
/*LINUX && I386*/         : "r" (RTESys_i386FeaturesEDX)
/*LINUX && I386*/         : "memory");
/*LINUX && I386*/ }

#endif
