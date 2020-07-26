/*
    fbv  --  simple image viewer for the linux framebuffer
    Copyright (C) 2000, 2001, 2003  Mateusz Golicz

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

#include <stdlib.h>
#include <assert.h>

unsigned char* simple_resize(unsigned char* orgin, int ox, int oy, int dx, int dy)
{
  unsigned char* cr = (unsigned char*) malloc(dx * dy * 3);
  assert(cr);
  unsigned char* l = cr;

  for (int j = 0; j < dy; j++, l += dx * 3)
  {
    unsigned char* p = orgin + (j * oy / dy * ox * 3);
    for (int i = 0, k = 0; i < dx; i++, k += 3)
    {
      int ip = i * ox / dx * 3;
      l[k] = p[ip];
      l[k + 1] = p[ip + 1];
      l[k + 2] = p[ip + 2];
    }
  }
  return (cr);
}

unsigned char* alpha_resize(unsigned char* alpha, int ox, int oy, int dx, int dy)
{
  unsigned char* cr = (unsigned char*) malloc(dx * dy);
  unsigned char* l = cr;

  for (int j = 0; j < dy; j++, l += dx)
  {
    unsigned char* p = alpha + (j * oy / dy * ox);
    for (int i = 0, k = 0; i < dx; i++)
      l[k++] = p[i * ox / dx];
  }

  return (cr);
}

unsigned char* color_average_resize(unsigned char* orgin, int ox, int oy, int dx, int dy)
{
  unsigned char* cr = (unsigned char*) malloc(dx * dy * 3);
  assert(cr);
  unsigned char* p = cr;

  for (int j = 0; j < dy; j++)
  {
    for (int i = 0; i < dx; i++, p += 3)
    {
      int xa = i * ox / dx;
      int ya = j * oy / dy;
      int xb = (i + 1) * ox / dx;
      if (xb >= ox) xb = ox - 1;
      int yb = (j + 1) * oy / dy;
      if (yb >= oy) yb = oy - 1;
      int r = 0, g = 0, b =0, sq = 0;
      for (int l = ya; l <= yb; l++)
      {
        unsigned char* q = orgin + ((l * ox + xa) * 3);
        for (int k = xa; k <= xb; k++, q += 3, sq++)
        {
          r += q[0];
          g += q[1];
          b += q[2];
        }
      }
      p[0] = r / sq;
      p[1] = g / sq;
      p[2] = b / sq;
    }
  }
  return (cr);
}
