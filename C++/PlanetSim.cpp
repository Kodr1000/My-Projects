#include <iostream>
#include <cmath>
#include <vector>

//Struktura pro Vektor v 3D prostoru --> můj vlastní datový typ, který má vždy 3 souřadnice
struct Vector3D{
    double x, y, z;

    //Constructor pro každý vytvořený vektor --> slouží k lepší inicializaci vektoru
    Vector3D(double _x, double _y, double _z) : x(_x), y(_y), z(_z){}

    //Použije se defaultní vektor pokud má vektor mít jiný počet argumentů
    Vector3D() = default;
};

//Funkce nulového vektoru --> vrací můj datový tyo Vector3D - (0.0, 0.0, 0.0)
Vector3D zero_vector(){
    //Proměnná zero_vector, která pojme Vector3D --> slouží k správnému vrácení mého datového typu
    Vector3D zero_vector;
    zero_vector.x = 0.0;
    zero_vector.y = 0.0;
    zero_vector.z = 0.0;
    //Vrací se můj Vector3D
    return zero_vector;
}

//Struktura, pro každé vytvořené těleso
struct Body{
    double mass;
    //Vektorové veličiny
    Vector3D position;
    Vector3D velocity;
    Vector3D force;

    //Constructor pro každé těleso, které má dané parametry
    Body(double m, Vector3D pos, Vector3D vel) : mass(m), position(pos), velocity(vel), force(zero_vector()){}
    //Pro jistotu defaultní constructor --> pokud by nějaké těleso mělo jiné parametry
    Body() = default;
};

//Výpočet "r**2", pomocí vectorů v1 a v2
double distance_squared(Vector3D v1, Vector3D v2){
    //Výpočet pomocí (finální - iniciální)**2
    double r = pow(v2.x - v1.x, 2) + pow(v2.y - v1.y, 2) + pow(v2.z - v1.z, 2);
    //Vrací se r**2
    return r;
}

//Vrací se Vector3D --> funkce pro odečítání vektorů
Vector3D subtract_vectors(Vector3D v1, Vector3D v2){
    //Proměnná datového typu Vector3D
    Vector3D result;
    result.x = v1.x - v2.x;
    result.y = v1.y - v2.y;
    result.z = v1.z - v2.z;
    //Výsledek odečítání vektorů
    return result;
}

//Vrací se Vector3D --> funkce pro násobení vektorů
Vector3D multiply_vector(Vector3D v, double scalar){
    //Proměnná datového typu Vector3D
    Vector3D result;
    result.x = v.x * scalar;
    result.y = v.y * scalar;
    result.z = v.z * scalar;
    //Vrací se Vector3D
    return result;
}

//Práce na originálních adresách (&) --> nechci kopie --- Výpočet síly
Vector3D calculate_force(const Body& b1, const Body& b2){
    //Konstanta tíhová síla
    const double G = 6.674 * pow(10, -11);
    //Rozdíl vzdáleností (r2 a r1)
    Vector3D r_vec = subtract_vectors(b2.position, b1.position);
    //Vzdálenost r**2 pro výpočet výsledné síly
    double r_sq = distance_squared(b1.position, b2.position);

    //Výpočet vzdálenosti
    double r = sqrt(r_sq);
    //Vzdálenost r**3
    double r_cubed = r * r_sq;

    //Mezivýpočet pro vzorec síly
    double K = (G * b1.mass * b2.mass) / r_cubed;
    //Násobení vektorů --> síla je vektorová veličina
    Vector3D F = multiply_vector(r_vec, K);
    //Vrácení síly
    return F;
}

//Funkce pro sčítání vektorů
Vector3D add_vectors(Vector3D v1, Vector3D v2){
    Vector3D result;
    result.x = v1.x + v2.x;
    result.y = v1.y + v2.y;
    result.z = v1.z + v2.z;
    return result;
}

//Funkce pro aktualizaci tělesa - bere adresu od struktury 'Body' a dává ji do proměnné 'body'
void update_body(Body& body, double dt){
    //Výpočet zrychlení --> přístup k originálním datům 'body' (nikoli ke kopiím)
    Vector3D accelaration = multiply_vector(body.force, 1.0 / body.mass);

    //Delta rychlosti
    Vector3D delta_velocity = multiply_vector(accelaration, dt);
    //Výpočet nové rychlost
    body.velocity = add_vectors(body.velocity, delta_velocity);

    //Výpočet nové pozice
    Vector3D delta_position = multiply_vector(body.velocity, dt);
    body.position = add_vectors(body.position, delta_position);
}

int main(){
    //Array typu 'Body' --> pro ukládání jednotlivých těles
    std::vector<Body> bodies;

    //Vytvoření těles --> s pomocí constructor
    Body Sun(1000.0, Vector3D(0, 0, 0), Vector3D(0, 0, 0));
    Body Planet(1.0, Vector3D(100.0, 0, 0), Vector3D(0, 5.0, 0));

    //Přidání těles do arraye
    bodies.push_back(Sun);
    bodies.push_back(Planet);

    //Pro každé těleso
    for (int i = 0; i < bodies.size(); i++){
        //Pro každé těleso, na které působí síla
        for (int j = i + 1; j < bodies.size(); j++){
            //Síla působící na 1. těleso --> dosazení do vzorce s parametry těles
            Vector3D F_ij = calculate_force(bodies[i], bodies[j]);
            //Součet vektorů pro sílu
            bodies[i].force = add_vectors(bodies[i].force, F_ij);

            //Síla působící na 2. těleso --> vzorec z fyziky --- F = -F
            Vector3D F_ji = multiply_vector(F_ij, -1.0);
            //Součet vektorů pro sílu
            bodies[j].force = add_vectors(bodies[j].force, F_ji);
        }
    }

    //Konstanty pro čas a kroky
    const double DT = 0.01;
    const int STEPS = 10000;

    //Pro každý krok z 'STEPS'
    for (int step = 0; step < STEPS; step++){
        //Pro každý krok - aktualizuj těleso
        for (size_t i = 0; i < bodies.size(); ++i){
            update_body(bodies[i], DT);
        }
        //Pro optimalizaci konzole --> každý 100 krok vypiš pozici tělesa, na které působí síla
        if (step % 100 == 0){
            std::cout << bodies[1].position.x << ", " << bodies[1].position.y << std::endl;
        }
    }

    return 0;
}