#include <stdio.h>

int main() {
    double height, width, depth;
    double dsp_density = 750, dvp_density = 800, wood_density = 600;
    double dvp_thickness = 0.5, dsp_thickness = 1.5, wood_thickness = 1.0;

    printf("height width depth (in centimeters): ");
    scanf("%lf %lf %lf", &height, &width, &depth);

    if (height < 180 || height > 220) printf("bad height\n");
    if (width < 80 || width > 120) printf("bad width\n");
    if (depth < 50 || depth > 90) printf("bad depth\n");

    double back_mass = height * width * dvp_thickness / 1000000 * dvp_density;
    double sides_mass = 2 * height * depth * dsp_thickness / 1000000 * dsp_density;
    double covers_mass = 2 * width * depth * dsp_thickness / 1000000 * dsp_density;
    double doors_mass = height * width * wood_thickness / 1000000 * wood_density;

    int shelf_count = (int)(height / 40) - 1;
    if (shelf_count < 0) shelf_count = 0;

    double shelf_width = width - 2 * dsp_thickness;
    double shelves_mass = shelf_count * shelf_width * depth * dsp_thickness / 1000000 * dsp_density;

    double total_mass = back_mass + sides_mass + covers_mass + doors_mass + shelves_mass;

    printf("%.2f\n", total_mass);

    return 0;
}