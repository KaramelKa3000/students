#include <stdio.h>

int main(void) {
    double h_cm, w_cm, d_cm;
    double rho_dvp, rho_dsp, rho_wood; /* кг/м^3 */

    printf("Введите h, w, d (в см): ");
    if (scanf("%lf %lf %lf", &h_cm, &w_cm, &d_cm) != 3) {
        return 1;
    }

    printf("Введите плотности ДВП, ДСП, дерева (кг/м^3): ");
    if (scanf("%lf %lf %lf", &rho_dvp, &rho_dsp, &rho_wood) != 3) {
        return 1;
    }

    /* Переводим в метры */
    double h = h_cm / 100.0;
    double w = w_cm / 100.0;
    double d = d_cm / 100.0;

    /* Задняя стенка из ДВП: толщина 5 мм = 0.005 м */
    double v_back = h * w * 0.005;

    /* Две боковины из ДСП: толщина 15 мм = 0.015 м */
    double v_sides = 2.0 * (h * d * 0.015);

    /* Верхняя и нижняя крышки из ДСП: толщина 15 мм = 0.015 м */
    double v_caps = 2.0 * (w * d * 0.015);

    /* Внутренние полки из ДСП через каждые 40 см (0.40 м) внутри высоты h */
    int shelves = (int)(h_cm / 40.0);
    if (shelves > 0 && (int)h_cm % 40 == 0) {
        shelves -= 1; /* полка на уровне крышки не дублируется */
    }
    if (shelves < 0) shelves = 0;
    double shelf_w = (w > 0.03) ? (w - 0.03) : w;
    double v_shelves = shelves * (shelf_w * d * 0.015);

    /* Две двери из дерева: суммарная ширина w, толщина 1 см = 0.01 м */
    double v_doors = h * w * 0.01;

    double mass = (v_back * rho_dvp)
                + ((v_sides + v_caps + v_shelves) * rho_dsp)
                + (v_doors * rho_wood);

    printf("Полок внутри: %d\n", shelves);
    printf("Масса шкафа: %.3f кг\n", mass);
    return 0;
}