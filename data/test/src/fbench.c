#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char tbfr[132];
static short current_surfaces;
static short paraxial;
static double clear_aperture;
static double aberr_lspher;
static double aberr_osc;
static double aberr_lchrom;
static double max_lspher;
static double max_osc;
static double max_lchrom;
static double radius_of_curvature;
static double object_distance;
static double ray_height;
static double axis_slope_angle;
static double from_index;
static double to_index;
static double spectral_line[9];
static double s[10][5];
static double od_sa[2][2];
static char outarr[8][80];
int itercount;
int niter = 1000;
static char *refarr[] = {"   Marginal ray          47.09479120920   0.04178472683", "   Paraxial ray          47.08372160249   0.04177864821", "Longitudinal spherical aberration:        -0.01106960671", "    (Maximum permissible):                 0.05306749907", "Offense against sine condition (coma):     0.00008954761", "    (Maximum permissible):                 0.00250000000", "Axial chromatic aberration:                0.00448229032", "    (Maximum permissible):                 0.05306749907"};
static double testcase[4][4] = {{27.050000000000001, 1.5137, 63.600000000000001, 0.52000000000000002}, {-16.68, 1., 0., 0.13800000000000001}, {-16.68, 1.6164000000000001, 36.700000000000003, 0.38}, {-78.099999999999994, 1., 0., 0.}};
static void transit_surface() {
  double iang, rang, iang_sin, rang_sin, old_axis_slope_angle, sagitta;
  if (paraxial) {
    if (radius_of_curvature != 0.) {
      if (object_distance == 0.) {
        axis_slope_angle = 0.;
        iang_sin = ray_height / radius_of_curvature;
      } else
        iang_sin = ((object_distance - radius_of_curvature) / radius_of_curvature) * axis_slope_angle;
      rang_sin = (from_index / to_index) * iang_sin;
      old_axis_slope_angle = axis_slope_angle;
      axis_slope_angle = axis_slope_angle + iang_sin - rang_sin;
      if (object_distance != 0.)
        ray_height = object_distance * old_axis_slope_angle;
      object_distance = ray_height / axis_slope_angle;
      return;
    }
    object_distance = object_distance * (to_index / from_index);
    axis_slope_angle = axis_slope_angle * (from_index / to_index);
    return;
  }
  if (radius_of_curvature != 0.) {
    if (object_distance == 0.) {
      axis_slope_angle = 0.;
      iang_sin = ray_height / radius_of_curvature;
    } else {
      iang_sin = ((object_distance - radius_of_curvature) / radius_of_curvature) * sin(axis_slope_angle);
    }
    iang = asin(iang_sin);
    rang_sin = (from_index / to_index) * iang_sin;
    old_axis_slope_angle = axis_slope_angle;
    axis_slope_angle = axis_slope_angle + iang - asin(rang_sin);
    sagitta = sin((old_axis_slope_angle + iang) / 2.);
    sagitta = 2. * radius_of_curvature * sagitta * sagitta;
    object_distance = ((radius_of_curvature * sin(old_axis_slope_angle + iang)) * (1. / tan(axis_slope_angle))) + sagitta;
    return;
  }
  rang = -asin((from_index / to_index) * sin(axis_slope_angle));
  object_distance = object_distance * ((to_index * cos(-rang)) / (from_index * cos(axis_slope_angle)));
  axis_slope_angle = -rang;
}
static int trace_line(line, ray_h)
int line;
double ray_h;
{
  int i;
  object_distance = 0.;
  ray_height = ray_h;
  from_index = 1.;
  for (i = 1; i <= current_surfaces; i++) {
    radius_of_curvature = s[i][1];
    to_index = s[i][2];
    if (to_index > 1.)
      to_index = to_index + ((spectral_line[4] - spectral_line[line]) / (spectral_line[3] - spectral_line[6])) * ((s[i][2] - 1.) / s[i][3]);
    transit_surface();
    from_index = to_index;
    if (i < current_surfaces)
      object_distance = object_distance - s[i][4];
  }
}
int main(argc, argv)
int argc;
char *argv[];
{
  int i, j, k, errors;
  double od_fline, od_cline;
  spectral_line[1] = 7621.;
  spectral_line[2] = 6869.9549999999999;
  spectral_line[3] = 6562.8159999999998;
  spectral_line[4] = 5895.9440000000004;
  spectral_line[5] = 5269.5569999999998;
  spectral_line[6] = 4861.3440000000001;
  spectral_line[7] = 4340.4769999999999;
  spectral_line[8] = 3968.4940000000001;
  niter = 1000000;
  clear_aperture = 4.;
  current_surfaces = (short)4;
  for (i = 0; i < current_surfaces; i++)
    for (j = 0; j < 4; j++)
      s[1 + i][1 + j] = testcase[i][j];
  puts("Ready to begin John Walker's floating point accuracy");
  printf("and performance benchmark.  %d iterations will be made.\n\n", niter);
  printf("\nMeasured run time in seconds should be divided by %.f\n", niter / 1000.);
  puts("to normalise for reporting results.  For archival results,");
  puts("adjust iteration count so the benchmark runs about five minutes.\n");
  for (itercount = 0; itercount < niter; itercount++) {
    for (paraxial = (short)0; paraxial <= 1; paraxial++) {
      trace_line(4, clear_aperture / 2.);
      od_sa[paraxial][0] = object_distance;
      od_sa[paraxial][1] = axis_slope_angle;
    }
    paraxial = (short)0;
    trace_line(3, clear_aperture / 2.);
    od_cline = object_distance;
    trace_line(6, clear_aperture / 2.);
    od_fline = object_distance;
    aberr_lspher = od_sa[1][0] - od_sa[0][0];
    aberr_osc = 1. - (od_sa[1][0] * od_sa[1][1]) / (sin(od_sa[0][1]) * od_sa[0][0]);
    aberr_lchrom = od_fline - od_cline;
    max_lspher = sin(od_sa[0][1]);
    max_lspher = 9.2600000000000001E-5 / (max_lspher * max_lspher);
    max_osc = 0.0025000000000000001;
    max_lchrom = max_lspher;
  }
  sprintf(outarr[0], "%15s   %21.11f  %14.11f", "Marginal ray", od_sa[0][0], od_sa[0][1]);
  sprintf(outarr[1], "%15s   %21.11f  %14.11f", "Paraxial ray", od_sa[1][0], od_sa[1][1]);
  sprintf(outarr[2], "Longitudinal spherical aberration:      %16.11f", aberr_lspher);
  sprintf(outarr[3], "    (Maximum permissible):              %16.11f", max_lspher);
  sprintf(outarr[4], "Offense against sine condition (coma):  %16.11f", aberr_osc);
  sprintf(outarr[5], "    (Maximum permissible):              %16.11f", max_osc);
  sprintf(outarr[6], "Axial chromatic aberration:             %16.11f", aberr_lchrom);
  sprintf(outarr[7], "    (Maximum permissible):              %16.11f", max_lchrom);
  errors = 0;
  for (i = 0; i < 8; i++) {
    if (strcmp(outarr[i], refarr[i]) != 0) {
      printf("\nError in results on line %d...\n", 1 + i);
      printf("Expected:  \"%s\"\n", refarr[i]);
      printf("Received:  \"%s\"\n", outarr[i]);
      printf("(Errors)    ");
      k = strlen(refarr[i]);
      for (j = 0; j < k; j++) {
        putchar(refarr[i][j] == outarr[i][j] ? 32 : 94);
        if (refarr[i][j] != outarr[i][j])
          errors++;
      }
      putchar(10);
    }
  }
  if (errors > 0) {
    printf("\n%d error%s in results.  This is VERY SERIOUS.\n", errors, errors > 1 ? "s" : "");
  } else
    puts("\nNo errors in results.");
  return 0;
}
