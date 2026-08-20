#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void fourn(data, nn, ndim, isign) double data[];
int nn[];
int ndim;
int isign;
{
  register int i1, i2, i3;
  int i2rev, i3rev, ip1, ip2, ip3, ifp1, ifp2;
  int ibit, idim, k1, k2, n, nprev, nrem, ntot;
  double tempi, tempr;
  double theta, wi, wpi, wpr, wr, wtemp;
  ntot = 1;
  for (idim = 1; idim <= ndim; idim++)
    ntot *= nn[idim];
  nprev = 1;
  for (idim = ndim; idim >= 1; idim--) {
    n = nn[idim];
    nrem = ntot / (n * nprev);
    ip1 = nprev << 1;
    ip2 = ip1 * n;
    ip3 = ip2 * nrem;
    i2rev = 1;
    for (i2 = 1; i2 <= ip2; i2 += ip1) {
      if (i2 < i2rev) {
        for (i1 = i2; i1 <= i2 - 2 + ip1; i1 += 2) {
          for (i3 = i1; i3 <= ip3; i3 += ip2) {
            i3rev = i2rev + i3 - i2;
            tempr = (data[i3]);
            (data[i3]) = (data[i3rev]);
            (data[i3rev]) = tempr;
            tempr = (data[1 + i3]);
            (data[1 + i3]) = (data[1 + i3rev]);
            (data[1 + i3rev]) = tempr;
          }
        }
      }
      ibit = ip2 >> 1;
      while (ibit >= ip1 && i2rev > ibit) {
        i2rev -= ibit;
        ibit >>= 1;
      }
      i2rev += ibit;
    }
    ifp1 = ip1;
    while (ifp1 < ip2) {
      ifp2 = ifp1 << 1;
      theta = 6.2831853071795898 * isign / (ifp2 / ip1);
      wtemp = sin(0.5 * theta);
      wpr = -2. * wtemp * wtemp;
      wpi = sin(theta);
      wr = 1.;
      wi = 0.;
      for (i3 = 1; i3 <= ifp1; i3 += ip1) {
        for (i1 = i3; i1 <= i3 - 2 + ip1; i1 += 2) {
          for (i2 = i1; i2 <= ip3; i2 += ifp2) {
            k1 = i2;
            k2 = k1 + ifp1;
            tempr = wr * data[k2] - wi * data[1 + k2];
            tempi = wr * data[1 + k2] + wi * data[k2];
            data[k2] = data[k1] - tempr;
            data[1 + k2] = data[1 + k1] - tempi;
            data[k1] += tempr;
            data[1 + k1] += tempi;
          }
        }
        wr = (wtemp = wr) * wpr - wi * wpi + wr;
        wi = wi * wpr + wtemp * wpi + wi;
      }
      ifp1 = ifp2;
    }
    nprev *= n;
  }
}
int main() {
  int i, j, k, l, m, npasses = 63, faedge;
  double *fdata;
  static int nsize[] = {0, 0, 0};
  long fanum, fasize;
  double mapbase, mapscale, rmin, rmax, imin, imax;
  faedge = 256;
  fanum = faedge * faedge;
  fasize = (16ULL * (1LL + fanum));
  nsize[1] = nsize[2] = faedge;
  fdata = (double *)malloc(fasize);
  if (fdata == ((void *)0)) {
    fwrite("Can't allocate data array.\n", 1ULL, 27ULL, stderr);
    exit(1);
  }
  memset(fdata, 0, fasize);
  for (i = 0; i < faedge; i++) {
    for (j = 0; j < faedge; j++) {
      if (((i & 15) == 8) || ((j & 15) == 8))
        fdata[1 + 2 * (faedge * (i) + (j))] = 128.;
    }
  }
  for (i = 0; i < npasses; i++) {
    fourn(fdata, nsize, 2, 1);
    fourn(fdata, nsize, 2, -1);
  }
  {
    double r, ij, ar, ai;
    rmin = 1.0E+10;
    rmax = -1.0E+10;
    imin = 1.0E+10;
    imax = -1.0E+10;
    ar = 0.;
    ai = 0.;
    for (i = 1; i <= fanum; i += 2) {
      r = fdata[i];
      ij = fdata[1 + i];
      ar += r;
      ai += ij;
      rmin = ((r) <= (rmin) ? (r) : (rmin));
      rmax = ((r) > (rmax) ? (r) : (rmax));
      imin = ((ij) <= (imin) ? (ij) : (imin));
      imax = ((ij) > (imax) ? (ij) : (imax));
    }
    mapbase = rmin;
    mapscale = 255. / (rmax - rmin);
  }
  m = 0;
  for (i = 0; i < faedge; i++) {
    for (j = 0; j < faedge; j++) {
      k = (fdata[1 + 2 * (faedge * (i) + (j))] - mapbase) * mapscale;
      l = (((i & 15) == 8) || ((j & 15) == 8)) ? 255 : 0;
      if (k != l) {
        m++;
        fprintf(stderr, "Wrong answer at (%d,%d)!  Expected %d, got %d.\n", i, j, l, k);
      }
    }
  }
  if (m == 0) {
    fprintf(stderr, "%d passes.  No errors in results.\n", npasses);
  } else {
    fprintf(stderr, "%d passes.  %d errors in results.\n", npasses, m);
  }
  return 0;
}
