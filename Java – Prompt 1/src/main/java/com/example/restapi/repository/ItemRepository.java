package com.example.restapi.repository;

import com.example.restapi.entity.Item;
import com.example.restapi.entity.User;
import org.springframework.data.domain.Page;
import org.springframework.data.domain.Pageable;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;
import org.springframework.stereotype.Repository;
import java.util.List;
import java.util.Optional;

@Repository
public interface ItemRepository extends JpaRepository<Item, Long> {
    
    Page<Item> findByUser(User user, Pageable pageable);
    
    List<Item> findByUser(User user);
    
    Optional<Item> findByIdAndUser(Long id, User user);
    
    @Query("SELECT i FROM Item i WHERE i.user = :user AND " +
           "(LOWER(i.title) LIKE LOWER(CONCAT('%', :search, '%')) OR " +
           "LOWER(i.description) LIKE LOWER(CONCAT('%', :search, '%')))")
    Page<Item> findByUserAndSearch(@Param("user") User user, 
                                    @Param("search") String search, 
                                    Pageable pageable);
    
    Page<Item> findByUserAndCategory(User user, String category, Pageable pageable);
    
    Page<Item> findByUserAndInStock(User user, Boolean inStock, Pageable pageable);
}
