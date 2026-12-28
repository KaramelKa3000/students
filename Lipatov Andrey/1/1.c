#include <stdio.h>

int main() {
    double height, width, depth;
    
    // Плотности материалов (кг/м³)
    double rho_dsp  = 700.0;   // ДСП
    double rho_dvp  = 800.0;   // ДВП
    double rho_wood = 600.0;   // Дерево

    // Толщины деталей (в метрах)
    const double t_back   = 0.005;   // задняя стенка
    const double t_side   = 0.015;   // боковины
    const double t_panel  = 0.015;   // верх и низ
    const double t_shelf  = 0.015;   // полки
    const double t_door   = 0.01;    // двери

    printf("Enter height (m, 1.8–2.2): ");
    if (scanf("%lf", &height) != 1 || height < 1.8 || height > 2.2) {
        printf("Error: height must be between 1.8 and 2.2 m.\n");
        return 1;
    }

    printf("Enter width (m, 0.8–1.2): ");
    if (scanf("%lf", &width) != 1 || width < 0.8 || width > 1.2) {
        printf("Error: width must be between 0.8 and 1.2 m.\n");
        return 1;
    }

    printf("Enter depth (m, 0.5–0.9): ");
    if (scanf("%lf", &depth) != 1 || depth < 0.5 || depth > 0.9) {
        printf("Error: depth must be between 0.5 and 0.9 m.\n");
        return 1;
    }

    int shelves = (int)(height / 0.4) - 1;
    if (shelves < 0) {
        shelves = 0;
    }

    double m_back    = rho_dvp * height * width * t_back;                 // задняя стенка (1 шт)
    double m_sides   = 2 * rho_dsp * height * depth * t_side;            // боковины (2 шт)
    double m_panels  = 2 * rho_dsp * width * depth * t_panel;            // верх и низ (2 шт)
    double m_doors   = 2 * rho_wood * height * (width / 2.0) * t_door;   // двери (2 створки)
    double m_shelves = shelves * rho_dsp * width * depth * t_shelf;       // полки (shelves шт)

    double total_mass = m_back + m_sides + m_panels + m_doors + m_shelves;

    printf("\n--- Results ---\n");
    printf("Shelves count: %d\n", shelves);
    printf("Total cabinet mass: %.2f kg\n", total_mass);

    return 0;
}