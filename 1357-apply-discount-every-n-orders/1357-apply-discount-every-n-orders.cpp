
class Cashier {
private:
    int n;
    int discount;
    int customerCount = 0;

    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {

        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {

        customerCount++;

        double subtotal = 0;

        for (int j = 0; j < product.size(); j++) {

            int price = priceMap[product[j]];

            subtotal += price * amount[j];
        }

        if (customerCount % n == 0) {
            subtotal = subtotal * (100 - discount) / 100.0;
        }

        return subtotal;
    }
};
