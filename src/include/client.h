#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <utility>
#include <vector>
#include <set>
#include <algorithm>

extern int rows;         // The count of rows of the game map.
extern int columns;      // The count of columns of the game map.
extern int total_mines;  // The count of mines of the game map.

// You MUST NOT use any other external variables except for rows, columns and total_mines.

// Global variables for game state
std::vector<std::vector<char>> client_map;  // Current visible state (renamed to avoid conflict)
std::set<std::pair<int, int>> visited_cells;
std::set<std::pair<int, int>> marked_cells;
int visited_count = 0;
int marked_count = 0;

/**
 * @brief The definition of function Execute(int, int, bool)
 *
 * @details This function is designed to take a step when player the client's (or player's) role, and the implementation
 * of it has been finished by TA. (I hope my comments in code would be easy to understand T_T) If you do not understand
 * the contents, please ask TA for help immediately!!!
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 * @param type The type of operation to a certain block.
 * If type == 0, we'll execute VisitBlock(row, column).
 * If type == 1, we'll execute MarkMine(row, column).
 * If type == 2, we'll execute AutoExplore(row, column).
 * You should not call this function with other type values.
 */
void Execute(int r, int c, int type);

/**
 * @brief The definition of function InitGame()
 *
 * @details This function is designed to initialize the game. It should be called at the beginning of the game, which
 * will read the scale of the game map and the first step taken by the server (see README).
 */
void InitGame() {
  // TODO (student): Initialize all your global variables!
  int first_row, first_column;
  std::cin >> first_row >> first_column;
  Execute(first_row, first_column, 0);
}

/**
 * @brief The definition of function ReadMap()
 *
 * @details This function is designed to read the game map from stdin when playing the client's (or player's) role.
 * Since the client (or player) can only get the limited information of the game map, so if there is a 3 * 3 map as
 * above and only the block (2, 0) has been visited, the stdin would be
 *     ???
 *     12?
 *     01?
 */
void ReadMap() {
  // Read the current game map state
  client_map.resize(rows);
  for (int i = 0; i < rows; i++) {
    client_map[i].resize(columns);
    for (int j = 0; j < columns; j++) {
      std::cin >> client_map[i][j];
    }
  }
}

/**
 * @brief The definition of function Decide()
 *
 * @details This function is designed to decide the next step when playing the client's (or player's) role. Open up your
 * mind and make your decision here! Caution: you can only execute once in this function.
 */
// Helper function to get adjacent cells
std::vector<std::pair<int, int>> get_adjacent(int r, int c) {
  std::vector<std::pair<int, int>> adjacent;
  for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr;
      int nc = c + dc;
      if (nr >= 0 && nr < rows && nc >= 0 && nc < columns) {
        adjacent.push_back({nr, nc});
      }
    }
  }
  return adjacent;
}

// Helper function to count adjacent cells of a specific type
int count_adjacent_type(int r, int c, char type) {
  int count = 0;
  for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr;
      int nc = c + dc;
      if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && client_map[nr][nc] == type) {
        count++;
      }
    }
  }
  return count;
}

void Decide() {
  // Simple but effective strategy

  // 1. Look for obvious safe moves (auto-explore)
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (client_map[i][j] >= '1' && client_map[i][j] <= '8') {
        int mine_count = client_map[i][j] - '0';
        int marked_around = 0;

        // Count marked mines around
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && client_map[nr][nc] == '@') {
              marked_around++;
            }
          }
        }

        // Auto-explore if all mines are marked
        if (marked_around == mine_count) {
          Execute(i, j, 2);
          return;
        }
      }
    }
  }

  // 2. Visit cells adjacent to numbered cells
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (client_map[i][j] == '?') {
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < columns &&
                client_map[nr][nc] >= '0' && client_map[nr][nc] <= '8') {
              Execute(i, j, 0);
              return;
            }
          }
        }
      }
    }
  }

  // 3. Visit first unknown cell
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (client_map[i][j] == '?') {
        Execute(i, j, 0);
        return;
      }
    }
  }
}

#endif