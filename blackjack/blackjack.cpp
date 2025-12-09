
#include <iostream>
#include <string>
#include <vector>
#include <ctime>


enum Rank{TWO = 2, THREE, FOUR, FIVE , SIX , SEVEN , EIGHT, NINE, TEN, JACK, QUEEN, KING , ACE};
enum Suit{HEARTS, DIAMONDS, CLUBS, SPADES};



class Card {
private:
	Rank rank;
	Suit suit;
public:
	Card(Rank r, Suit s) {
		rank = r;
		suit = s;
	}

	int GetValue() {
		if (rank == ACE) {
			return 11;
		}
		if (rank > 10) {
			return 10;
		}
		return rank;
	}

	void Print_from_Card() {

		std::cout << "Rank and suit of card: ";

		switch (rank) {
		case TWO: std::cout << "2"; break;
		case THREE: std::cout << "3"; break;
		case FOUR: std::cout << "4"; break;
		case FIVE: std::cout << "5"; break;
		case SIX: std::cout << "6"; break;
		case SEVEN: std::cout << "7"; break;
		case EIGHT: std::cout << "8"; break;
		case NINE: std::cout << "9"; break;
		case TEN: std::cout << "10"; break;
		case JACK: std::cout << "J"; break;
		case QUEEN: std::cout << "Q"; break;
		case KING: std::cout << "K"; break;
		case ACE: std::cout << "A"; break;
		}

		std::cout << " ";

		switch (suit) {
		case HEARTS: std::cout << "Hearts"; break;
		case DIAMONDS: std::cout << "Diamonds"; break;
		case CLUBS: std::cout << "Clubs"; break;
		case SPADES: std::cout << "Spades"; break;
		}

		std::cout << std::endl;
	}
};


class Deck {
private:
	std::vector<Card> cards;
public:
	Deck() {
		for (int i = HEARTS; i <= SPADES; i++) {
			for (int j = TWO; j <= ACE; j++) {
				Card newCard((Rank)j, (Suit)i);
				cards.push_back(newCard);
			}
		}
	}

	void Shuffle() {
		for (int i = 0; i < cards.size(); i++) {
			int random = rand() % 52;

			Card temp = cards[i];
			cards[i] = cards[random];
			cards[random] = temp;
			

		}
	}

	Card Deal() {
		if (cards.empty()) {
			std::cout << "\nSomething wrong! Your deck is empty!" << std::endl;
		}
		else {
			Card last_card = cards.back();
			cards.pop_back();
			return last_card;
		}
	}

};


class Hand {
private:
	std::vector<Card> hand;
public:

	void Add(Card c) {
		hand.push_back(c);
	}

	void Clear() {
		hand.erase(hand.begin(), hand.end());
	}

	void Print_from_Hand() {
		for (int i = 0; i < hand.size(); i++) {
			hand[i].Print_from_Card();
		}
	}

	int GetTotal() {
		int sum = 0;
		int aceCount = 0;

		for (int i = 0; i < hand.size(); i++) {
			int value = hand[i].GetValue();

			if (value == 11) {
				aceCount++;
			}

			sum += value;
		}

		while (sum > 21 && aceCount > 0) {
			sum -= 10;
			aceCount--;
		}
		return sum;
	}

};


int main() {
	srand(time(0));

	Deck deck;
	deck.Shuffle();
	Hand player;
	Hand dealer;

	player.Add(deck.Deal());
	player.Add(deck.Deal());
	dealer.Add(deck.Deal());
	dealer.Add(deck.Deal());
	
	std::cout << "\nPlayer hand: " << std::endl;
	player.Print_from_Hand();
	std::cout << "Total points in Player hand: " << player.GetTotal() << std::endl;

	std::cout << "\nDealer hand: " << std::endl;
	dealer.Print_from_Hand();
	std::cout << "Total points in Dealer hand: " << dealer.GetTotal() << std::endl;

	while (true) {

		char Hit_or_Stand;
		std::cout << "\nPlease tell me do you want to add cards (H) or leave them as is (S): ";
		std::cin >> Hit_or_Stand;

		if (Hit_or_Stand == 'H') {
			player.Add(deck.Deal());
			player.Print_from_Hand();
			std::cout << "\nTotal points in Player hand: " << player.GetTotal() << std::endl;
			if (player.GetTotal() > 21) {
				std::cout << "\nYou lose!" << std::endl;
				exit(0);
			}
		}
	else if (Hit_or_Stand == 'S') {
			break;
		}
	}

	while (dealer.GetTotal() < 17) {
		dealer.Add(deck.Deal());
		dealer.Print_from_Hand();
		std::cout << "\nDealer take one more card!" << std::endl;
		std::cout << "\nTotal points in Dealer hand: " << dealer.GetTotal() << std::endl;
			}
			if (dealer.GetTotal() > 21) {
				std::cout << "\nYou win!" << std::endl;
				exit(0);
			}

		if (player.GetTotal() > dealer.GetTotal()) {
			std::cout << "\nYou win!" << std::endl;
		}
		else if (player.GetTotal() == dealer.GetTotal()) {
			std::cout << "\nDraw!" << std::endl;
		}
		else {
			std::cout << "\nYou lose!" << std::endl;
		}

		return 0;
	}