package com.longbridge.asset;

/**
 * A structured postal address of a withdrawal's payee.
 */
public class WithdrawalPayeeAddress {
    private String address;
    private String building;
    private String street;
    private String city;
    private String state;
    private String country;
    private String postcode;

    /**
     * Returns the full address.
     *
     * @return the full address
     */
    public String getAddress() {
        return address;
    }

    /**
     * Returns the building.
     *
     * @return the building
     */
    public String getBuilding() {
        return building;
    }

    /**
     * Returns the street.
     *
     * @return the street
     */
    public String getStreet() {
        return street;
    }

    /**
     * Returns the city.
     *
     * @return the city
     */
    public String getCity() {
        return city;
    }

    /**
     * Returns the state or province.
     *
     * @return the state or province
     */
    public String getState() {
        return state;
    }

    /**
     * Returns the country.
     *
     * @return the country
     */
    public String getCountry() {
        return country;
    }

    /**
     * Returns the postcode.
     *
     * @return the postcode
     */
    public String getPostcode() {
        return postcode;
    }

    @Override
    public String toString() {
        return "WithdrawalPayeeAddress [" + "address=" + address + ", " + "building=" + building + ", " + "street=" + street + ", " + "city=" + city + ", " + "state=" + state + ", " + "country=" + country + ", " + "postcode=" + postcode + "]";
    }
}
