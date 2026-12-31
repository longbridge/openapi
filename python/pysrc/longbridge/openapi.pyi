from datetime import date, datetime, time
from decimal import Decimal
from typing import (
    Any,
    AsyncIterator,
    Awaitable,
    Callable,
    Coroutine,
    Iterator,
    List,
    Optional,
    Tuple,
    Type,
)

class ErrorKind:
    """
    Error kind
    """

    class Http(ErrorKind):
        """
        HTTP error
        """

    class OpenApi(ErrorKind):
        """
        OpenApi error
        """

    class Other(ErrorKind):
        """
        Other error
        """

    class OAuth(ErrorKind):
        """
        OAuth error
        """

class OpenApiException(Exception):
    """
    OpenAPI exception
    """

    kind: ErrorKind
    """
    Error kind
    """

    code: Optional[int]
    """
    Error code: the HTTP status or OpenAPI code returned by the server, or for
    ``ErrorKind.OAuth`` a stable code identifying the failure (1 no token available, 2 no refresh token, 3 refresh failed, 4 revoke failed, 5 authorization failed, 6 authorization timeout, 7 code exchange failed, 8 CSRF mismatch, 9 callback bind failed, 10 local address failed, 11 callback channel closed, 12 no home dir, 13 token file read, 14 token file parse, 15 token file write, 16 token file delete, 17 create dir failed, 18 serialize token, 0 other).
    `None` for other client-side errors.
    """

    trace_id: Optional[str]
    """
    Trace ID of the request, if any
    """

    message: str
    """
    Error message
    """

    def __init__(
        self,
        kind: ErrorKind,
        code: Optional[int],
        trace_id: Optional[str],
        message: str,
    ) -> None: ...

class HttpClient:
    """
    A HTTP client for Longbridge OpenAPI.
    """

    @staticmethod
    def from_apikey(
        app_key: str,
        app_secret: str,
        access_token: str,
        http_url: Optional[str] = None,
    ) -> HttpClient:
        """
        Create a new ``HttpClient`` using API Key authentication.

        ``LONGBRIDGE_HTTP_URL`` is read from the environment automatically.
        Passing ``http_url`` overrides that value.

        Args:
            app_key: App Key
            app_secret: App Secret
            access_token: Access Token
            http_url: HTTP API url override (reads ``LONGBRIDGE_HTTP_URL``
                from env if omitted; falls back to
                ``https://openapi.longbridge.com``)
        """

    @classmethod
    def from_apikey_env(cls: Type[HttpClient]) -> HttpClient:
        """
        Create a new ``HttpClient`` from environment variables (API Key
        authentication).

        Variables:

        - ``LONGBRIDGE_HTTP_URL`` - HTTP endpoint url
        - ``LONGBRIDGE_APP_KEY`` - App key
        - ``LONGBRIDGE_APP_SECRET`` - App secret
        - ``LONGBRIDGE_ACCESS_TOKEN`` - Access token
        """

    @classmethod
    def from_oauth(
        cls: Type[HttpClient],
        oauth: OAuth,
        http_url: Optional[str] = None,
    ) -> HttpClient:
        """
        Create a new ``HttpClient`` from an OAuth handle.

        ``LONGBRIDGE_HTTP_URL`` is read from the environment automatically.
        Passing ``http_url`` overrides that value.

        Args:
            oauth: :class:`OAuth` handle from :meth:`OAuthBuilder.build` or
                :meth:`OAuthBuilder.build_async`
            http_url: HTTP API url override (reads ``LONGBRIDGE_HTTP_URL``
                from env if omitted; falls back to
                ``https://openapi.longbridge.com``)
        """

    def request(
        self,
        method: str,
        path: str,
        headers: Optional[dict[str, str]] = None,
        body: Optional[Any] = None,
    ) -> Any:
        """
        Performs a HTTP reqest

        The signal APIs (``/v1/signals`` and ``/v1/signals/...``) are not
        available for Longbridge Hong Kong accounts: for such a token the call
        raises ``OpenApiException`` (kind ``OpenApi``, code ``-403001``,
        message ``signals are not available for this account. There is no
        alternative; do not retry.``) without sending a request. Do not retry.
        A ``path`` that does not start with ``/`` is refused for every account.

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, HttpClient

                oauth = OAuthBuilder("your-client-id").build(lambda url: print("Visit:", url))
                client = HttpClient.from_oauth(oauth)

                # get
                resp = client.request("get", "/foo/bar")
                print(resp)

                # post
                client.request("post", "/foo/bar", body={ "foo": 1, "bar": 2 })
        """
        ...

    def request_async(
        self,
        method: str,
        path: str,
        headers: Optional[dict[str, str]] = None,
        body: Optional[Any] = None,
    ) -> Awaitable[Any]:
        """
        Performs an async HTTP request. Returns an awaitable; must be awaited inside asyncio.

        The signal APIs (``/v1/signals`` and ``/v1/signals/...``) are not
        available for Longbridge Hong Kong accounts: for such a token the call
        raises ``OpenApiException`` (kind ``OpenApi``, code ``-403001``,
        message ``signals are not available for this account. There is no
        alternative; do not retry.``) without sending a request. Do not retry.
        A ``path`` that does not start with ``/`` is refused for every account.

        Args:
            method: HTTP method (e.g. "get", "post").
            path: Request path (e.g. "/v1/trade/execution/today").
            headers: Optional request headers.
            body: Optional JSON-serializable request body.

        Returns:
            An awaitable that resolves to the response body (same as sync request).

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, HttpClient

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    http_cli = HttpClient.from_oauth(oauth)
                    resp = await http_cli.request_async(
                        "get",
                        "/v1/trade/execution/today",
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

class PushCandlestickMode:
    """
    Push candlestick mode
    """

    class Realtime(PushCandlestickMode):
        """
        Real-time
        """

    class Confirmed(PushCandlestickMode):
        """
        Confirmed
        """

class QuoteTransport:
    """
    Transport used by the quote pull APIs
    """

    class WebSocket(QuoteTransport):
        """
        Send pull requests over the quote WebSocket connection (default)
        """

    class Http(QuoteTransport):
        """
        Send pull requests over HTTP (``POST /quote/*``) where the API has a
        REST equivalent, falling back to the WebSocket for the rest. Using
        only HTTP-backed APIs never opens a WebSocket connection.
        """

class OAuth:
    """
    OAuth 2.0 client handle for Longbridge OpenAPI.

    Obtain an instance via :meth:`OAuthBuilder.build` (blocking) or
    :meth:`AsyncOAuthBuilder.build` (async).  Pass it to
    :meth:`Config.from_oauth` or :meth:`HttpClient.from_oauth`.
    """

    def revoke(self) -> None:
        """
        Revoke the current token on the server (RFC 7009), blocking.

        The refresh token is revoked when present, otherwise the access token.
        Only the server is contacted; the cached token on disk
        (``~/.longbridge/openapi/tokens/<client_id>``) is left untouched.
        Call :meth:`clear` afterwards to drop it locally.
        """
    async def revoke_async(self) -> None:
        """Async version of :meth:`revoke`."""
    def clear(self) -> None:
        """
        Clear the token locally, blocking.

        Drops the in-memory token and deletes the cached token file
        (``~/.longbridge/openapi/tokens/<client_id>``). The server is not
        contacted; use :meth:`revoke` for that.
        """
    async def clear_async(self) -> None:
        """Async version of :meth:`clear`."""

class OAuthBuilder:
    """
    Builder for the OAuth 2.0 authorization flow.

    Args:
        client_id: OAuth 2.0 client ID from the Longbridge developer portal
        callback_port: TCP port for the local callback server (default 60355).
            Must match one of the redirect URIs registered for the client.

    Example (blocking)::

        from longbridge.openapi import OAuthBuilder, Config

        oauth = OAuthBuilder("your-client-id").build(
            lambda url: print("Open:", url)
        )
        config = Config.from_oauth(oauth)

    Example (async)::

        import asyncio
        from longbridge.openapi import OAuthBuilder, Config

        async def main():
            oauth = await OAuthBuilder("your-client-id").build_async(
                lambda url: print("Open:", url)
            )
            config = Config.from_oauth(oauth)

        asyncio.run(main())
    """

    def __init__(self, client_id: str, callback_port: Optional[int] = None) -> None: ...
    def build(self, on_open_url: Callable[[str], None]) -> OAuth:
        """
        Build an OAuth 2.0 client (blocking).

        If a valid token is already cached on disk
        (``~/.longbridge/openapi/tokens/<client_id>``) it is reused;
        otherwise the browser authorization flow is started and
        ``on_open_url`` is called with the authorization URL.

        Args:
            on_open_url: Callable that receives the authorization URL as a
                string.

        Returns:
            :class:`OAuth` handle
        """

    async def build_async(self, on_open_url: Callable[[str], None]) -> OAuth:
        """
        Build an OAuth 2.0 client (async).

        If a valid token is already cached on disk
        (``~/.longbridge/openapi/tokens/<client_id>``) it is reused;
        otherwise the browser authorization flow is started and
        ``on_open_url`` is called with the authorization URL.

        Args:
            on_open_url: Callable that receives the authorization URL as a
                string.

        Returns:
            Awaitable resolving to an :class:`OAuth` handle
        """

class Config:
    """
    Configuration options for Longbridge SDK

    Args:
        app_key: App Key
        app_secret: App Secret
        access_token: Access Token
        http_url: HTTP API url (default: ``https://openapi.longbridge.com``)
        quote_ws_url: Websocket url for quote API
        trade_ws_url: Websocket url for trade API
        language: Language identifier (default: ``Language.EN``)
        enable_overnight: Enable overnight quote (default: ``False``)
        push_candlestick_mode: Push candlestick mode
        enable_print_quote_packages: Print opened quote packages on connect
            (default: ``True``)
        log_path: Path for log files (default: no logs)
        quote_transport: Transport used by the quote pull APIs
            (default: ``QuoteTransport.WebSocket``)
    """

    @staticmethod
    def from_apikey(
        app_key: str,
        app_secret: str,
        access_token: str,
        http_url: Optional[str] = None,
        quote_ws_url: Optional[str] = None,
        trade_ws_url: Optional[str] = None,
        language: Optional[Type[Language]] = None,
        enable_overnight: bool = False,
        push_candlestick_mode: Type[PushCandlestickMode] = PushCandlestickMode.Realtime,
        enable_print_quote_packages: bool = True,
        log_path: Optional[str] = None,
        enable_papertrading: bool = False,
        quote_transport: Optional[Type[QuoteTransport]] = None,
    ) -> Config:
        """
        Create a new ``Config`` using API Key authentication.

        Optional environment variables are read automatically
        (``LONGBRIDGE_HTTP_URL``, ``LONGBRIDGE_LANGUAGE``,
        ``LONGBRIDGE_QUOTE_WS_URL``, ``LONGBRIDGE_TRADE_WS_URL``,
        ``LONGBRIDGE_ENABLE_OVERNIGHT``, ``LONGBRIDGE_PUSH_CANDLESTICK_MODE``,
        ``LONGBRIDGE_PRINT_QUOTE_PACKAGES``, ``LONGBRIDGE_LOG_PATH``,
        ``LONGBRIDGE_PAPERTRADING``, ``LONGBRIDGE_QUOTE_TRANSPORT``).
        Any explicit parameter overrides the corresponding env variable.

        Args:
            app_key: App Key
            app_secret: App Secret
            access_token: Access Token
            http_url: HTTP API url override (reads ``LONGBRIDGE_HTTP_URL``
                from env if omitted)
            quote_ws_url: Quote WS url override (reads
                ``LONGBRIDGE_QUOTE_WS_URL`` from env if omitted)
            trade_ws_url: Trade WS url override (reads
                ``LONGBRIDGE_TRADE_WS_URL`` from env if omitted)
            language: Language identifier override (reads
                ``LONGBRIDGE_LANGUAGE`` from env if omitted)
            enable_overnight: Enable overnight quote (default: ``False``)
            push_candlestick_mode: Push candlestick mode
            enable_print_quote_packages: Print opened quote packages on
                connect (default: ``True``)
            log_path: Path for log files (default: no logs)
            enable_papertrading: When ``True``, all API calls target the
                paper trading (simulation) environment.  The server validates
                the token: if it belongs to a real-money account the server
                returns an error.  Default: ``False`` (no restriction imposed
                by server).
            quote_transport: Transport used by the quote pull APIs (reads
                ``LONGBRIDGE_QUOTE_TRANSPORT`` from env if omitted; default:
                ``QuoteTransport.WebSocket``)
        """

    @classmethod
    def from_apikey_env(cls: Type[Config]) -> Config:
        """
        Create a new ``Config`` from environment variables (API Key
        authentication).

        It first gets the environment variables from the ``.env`` file in the
        current directory.

        Variables:

        - ``LONGBRIDGE_APP_KEY`` - App key
        - ``LONGBRIDGE_APP_SECRET`` - App secret
        - ``LONGBRIDGE_ACCESS_TOKEN`` - Access token
        - ``LONGBRIDGE_LANGUAGE`` - ``zh-CN``, ``zh-HK`` or ``en``
          (Default: ``en``)
        - ``LONGBRIDGE_HTTP_URL`` - HTTP endpoint url
        - ``LONGBRIDGE_QUOTE_WS_URL`` - Quote websocket endpoint url
        - ``LONGBRIDGE_TRADE_WS_URL`` - Trade websocket endpoint url
        - ``LONGBRIDGE_ENABLE_OVERNIGHT`` - ``true`` or ``false``
          (Default: ``false``)
        - ``LONGBRIDGE_PUSH_CANDLESTICK_MODE`` - ``realtime`` or ``confirmed``
          (Default: ``realtime``)
        - ``LONGBRIDGE_PRINT_QUOTE_PACKAGES`` - ``true`` or ``false``
          (Default: ``true``)
        - ``LONGBRIDGE_LOG_PATH`` - Log file directory (Default: no logs)
        - ``LONGBRIDGE_QUOTE_TRANSPORT`` - ``ws`` or ``http`` (Default: ``ws``)
        """

    @classmethod
    def from_oauth(
        cls: Type[Config],
        oauth: OAuth,
        http_url: Optional[str] = None,
        quote_ws_url: Optional[str] = None,
        trade_ws_url: Optional[str] = None,
        language: Optional[Type[Language]] = None,
        enable_overnight: Optional[bool] = None,
        push_candlestick_mode: Optional[Type[PushCandlestickMode]] = None,
        enable_print_quote_packages: Optional[bool] = None,
        log_path: Optional[str] = None,
        enable_papertrading: Optional[bool] = None,
        quote_transport: Optional[Type[QuoteTransport]] = None,
    ) -> Config:
        """
        Create a new ``Config`` for OAuth 2.0 authentication.

        OAuth 2.0 is the recommended authentication method — no app_secret or
        HMAC signatures required.

        Optional environment variables are read automatically
        (``LONGBRIDGE_HTTP_URL``, ``LONGBRIDGE_LANGUAGE``,
        ``LONGBRIDGE_QUOTE_WS_URL``, ``LONGBRIDGE_TRADE_WS_URL``,
        ``LONGBRIDGE_ENABLE_OVERNIGHT``, ``LONGBRIDGE_PUSH_CANDLESTICK_MODE``,
        ``LONGBRIDGE_PRINT_QUOTE_PACKAGES``, ``LONGBRIDGE_LOG_PATH``,
        ``LONGBRIDGE_PAPERTRADING``, ``LONGBRIDGE_QUOTE_TRANSPORT``).
        Any explicit parameter overrides the corresponding env variable.

        Args:
            oauth: :class:`OAuth` handle from :meth:`OAuthBuilder.build` or
                :meth:`AsyncOAuthBuilder.build`
            http_url: HTTP API url override (reads ``LONGBRIDGE_HTTP_URL``
                from env if omitted)
            quote_ws_url: Quote WS url override (reads
                ``LONGBRIDGE_QUOTE_WS_URL`` from env if omitted)
            trade_ws_url: Trade WS url override (reads
                ``LONGBRIDGE_TRADE_WS_URL`` from env if omitted)
            language: Language identifier override (reads
                ``LONGBRIDGE_LANGUAGE`` from env if omitted)
            enable_overnight: Enable overnight quote (optional)
            push_candlestick_mode: Push candlestick mode (optional)
            enable_print_quote_packages: Print opened quote packages on
                connect (optional)
            log_path: Path for log files (optional)
            enable_papertrading: When ``True``, all API calls target the
                paper trading (simulation) environment.  The server validates
                the token: if it belongs to a real-money account the server
                returns an error.  Default: ``None`` (no restriction imposed
                by server).
            quote_transport: Transport used by the quote pull APIs (optional)

        Returns:
            Config object
        """

    def refresh_access_token(
        self,
        expired_at: Optional[datetime] = None,
    ) -> str:
        """
        Gets a new ``access_token``.

        This method is only available when using **Legacy API Key**
        authentication (i.e. :meth:`Config.from_apikey`). It is not supported
        for OAuth 2.0 mode.

        Args:
            expired_at: The expiration time of the access token (default: 90
                days from now).

        Returns:
            New access token string
        """

    async def refresh_access_token_async(
        self,
        expired_at: Optional[datetime] = None,
    ) -> str:
        """
        Async version of :meth:`Config.refresh_access_token`. Returns an
        awaitable; must be awaited inside asyncio.

        This method is only available when using **Legacy API Key**
        authentication (i.e. :meth:`Config.from_apikey`). It is not supported
        for OAuth 2.0 mode.

        Args:
            expired_at: The expiration time of the access token (default: 90
                days from now).

        Returns:
            New access token string
        """

class Language:
    """
    Language identifier
    """

    class ZH_CN(Language):
        """
        zh-CN
        """

    class ZH_HK(Language):
        """
        zh-HK
        """

    class EN(Language):
        """
        en
        """

class Market:
    """
    Market
    """

    class Unknown(Market):
        """
        Unknown
        """

    class US(Market):
        """
        US market
        """

    class HK(Market):
        """
        HK market
        """

    class CN(Market):
        """
        CN market
        """

    class SG(Market):
        """
        SG market
        """

    class Crypto(Market):
        """
        Crypto market
        """

class PushQuote:
    """
    Quote message
    """

    last_done: Decimal
    """
    Latest price
    """

    open: Decimal
    """
    Open
    """

    high: Decimal
    """
    High
    """

    low: Decimal
    """
    Low
    """

    timestamp: datetime
    """
    Time of latest price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    trade_status: Type[TradeStatus]
    """
    Security trading status
    """

    trade_session: Type[TradeSession]
    """
    Trade session
    """

    current_volume: int
    """
    Increase volume between pushes
    """

    current_turnover: Decimal
    """
    Increase turnover between pushes
    """

class PushDepth:
    """
    Depth message
    """

    asks: List[Depth]
    """
    Ask depth
    """

    bids: List[Depth]
    """
    Bid depth
    """

class PushBrokers:
    """
    Brokers message
    """

    ask_brokers: List[Brokers]
    """
    Ask brokers
    """

    bid_brokers: List[Brokers]
    """
    Bid brokers
    """

class PushTrades:
    """
    Trades message
    """

    trades: List[Trade]
    """
    Trades data
    """

class PushCandlestick:
    """
    Candlestick updated event
    """

    period: Period
    """
    Period type
    """

    candlestick: Candlestick
    """
    Candlestick
    """

    is_confirmed: bool
    """
    Is confirmed
    """

class SubType:
    """
    Subscription flags
    """

    class Quote(SubType):
        """
        Quote
        """

    class Depth(SubType):
        """
        Depth
        """

    class Brokers(SubType):
        """
        Broker
        """

    class Trade(SubType):
        """
        Trade
        """

class DerivativeType:
    """
    Derivative type
    """

    class Option(DerivativeType):
        """
        US stock options
        """

    class Warrant(DerivativeType):
        """
        HK warrants
        """

class SecurityBoard:
    """
    Security board
    """

    class Unknown(SecurityBoard):
        """
        Unknown
        """

    class USMain(SecurityBoard):
        """
        US Pink Board
        """

    class USPink(SecurityBoard):
        """
        US Pink Board
        """

    class USDJI(SecurityBoard):
        """
        Dow Jones Industrial Average
        """

    class USNSDQ(SecurityBoard):
        """
        Nasdsaq Index
        """

    class USSector(SecurityBoard):
        """
        US Industry Board
        """

    class USOption(SecurityBoard):
        """
        US Option
        """

    class USOptionS(SecurityBoard):
        """
        US Sepecial Option
        """

    class HKEquity(SecurityBoard):
        """
        Hong Kong Equity Securities
        """

    class HKPreIPO(SecurityBoard):
        """
        HK PreIPO Security
        """

    class HKWarrant(SecurityBoard):
        """
        HK Warrant
        """

    class HKHS(SecurityBoard):
        """
        Hang Seng Index
        """

    class HKSector(SecurityBoard):
        """
        HK Industry Board
        """

    class SHMainConnect(SecurityBoard):
        """
        SH Main Board(Connect)
        """

    class SHMainNonConnect(SecurityBoard):
        """
        SH Main Board(Non Connect)
        """

    class SHSTAR(SecurityBoard):
        """
        SH Science and Technology Innovation Board
        """

    class CNIX(SecurityBoard):
        """
        CN Index
        """

    class CNSector(SecurityBoard):
        """
        CN Industry Board
        """

    class SZMainConnect(SecurityBoard):
        """
        SZ Main Board(Connect)
        """

    class SZMainNonConnect(SecurityBoard):
        """
        SZ Main Board(Non Connect)
        """

    class SZGEMConnect(SecurityBoard):
        """
        SZ Gem Board(Connect)
        """

    class SZGEMNonConnect(SecurityBoard):
        """
        SZ Gem Board(Non Connect)
        """

    class SGMain(SecurityBoard):
        """
        SG Main Board
        """

    class STI(SecurityBoard):
        """
        Singapore Straits Index
        """

    class SGSector(SecurityBoard):
        """
        SG Industry Board
        """

    class SPXIndex(SecurityBoard):
        """
        S&P 500 Index
        """

    class VIXIndex(SecurityBoard):
        """
        CBOE Volatility Index
        """

class Security:
    """
    Security
    """

    symbol: str
    """
    Security code
    """

    name_cn: str
    """
    Security name (zh-CN)
    """

    name_en: str
    """
    Security name (en)
    """

    name_hk: str
    """
    Security name (zh-HK)
    """

class SecurityListCategory:
    """
    Security list category
    """

    class Overnight(SecurityListCategory):
        """
        Overnight
        """

class SecurityStaticInfo:
    """
    The basic information of securities
    """

    symbol: str
    """
    Security code
    """

    name_cn: str
    """
    Security name (zh-CN)
    """

    name_en: str
    """
    Security name (en)
    """

    name_hk: str
    """
    Security name (zh-HK)
    """

    exchange: str
    """
    Exchange which the security belongs to
    """

    currency: str
    """
    Trading currency
    """

    lot_size: int
    """
    Lot size
    """

    total_shares: int
    """
    Total shares
    """

    circulating_shares: int
    """
    Circulating shares
    """

    hk_shares: int
    """
    HK shares (only HK stocks)
    """

    eps: Decimal
    """
    Earnings per share
    """

    eps_ttm: Decimal
    """
    Earnings per share (TTM)
    """

    bps: Decimal
    """
    Net assets per share
    """

    dividend_yield: Decimal
    """
    Dividend (per share), **not** the dividend yield (ratio).
    """

    stock_derivatives: List[Type[DerivativeType]]
    """
    Types of supported derivatives
    """

    board: Type[SecurityBoard]
    """
    Board
    """

class TradeStatus:
    """
    Security Status
    """

    class Normal(TradeStatus):
        """
        Normal
        """

    class Halted(TradeStatus):
        """
        Suspension
        """

    class Delisted(TradeStatus):
        """
        Delisted
        """

    class Fuse(TradeStatus):
        """
        Fuse
        """

    class PrepareList(TradeStatus):
        """
        Prepare List
        """

    class CodeMoved(TradeStatus):
        """
        Code Moved
        """

    class ToBeOpened(TradeStatus):
        """
        To Be Opened
        """

    class SplitStockHalts(TradeStatus):
        """
        Split Stock Halts
        """

    class Expired(TradeStatus):
        """
        Expired
        """

    class WarrantPrepareList(TradeStatus):
        """
        Warrant To BeListed
        """

    class Suspend(TradeStatus):
        """
        Suspend
        """

class PrePostQuote:
    """
    Quote of US pre/post market
    """

    last_done: Decimal
    """
    Latest price
    """

    timestamp: datetime
    """
    Time of latest price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    high: Decimal
    """
    High
    """

    low: Decimal
    """
    Low
    """

    prev_close: Decimal
    """
    Close of the last trade session
    """

class SecurityQuote:
    """
    Quote of securitity
    """

    symbol: str
    """
    Security code
    """

    last_done: Decimal
    """
    Latest price
    """

    prev_close: Decimal
    """
    Yesterday's close
    """

    open: Decimal
    """
    Open
    """

    high: Decimal
    """
    High
    """

    low: Decimal
    """
    Low
    """

    timestamp: datetime
    """
    Time of latest price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    trade_status: Type[TradeStatus]
    """
    Security trading status
    """

    pre_market_quote: Optional[PrePostQuote]
    """
    Quote of US pre market
    """

    post_market_quote: Optional[PrePostQuote]
    """
    Quote of US post market
    """

    overnight_quote: Optional[PrePostQuote]
    """
    Quote of US overnight market
    """

class OptionType:
    """
    Option type
    """

    class Unknown(OptionType):
        """
        Unknown
        """

    class American(OptionType):
        """
        American
        """

    class Europe(OptionType):
        """
        Europe
        """

class OptionDirection:
    """
    Option direction
    """

    class Unknown(OptionDirection):
        """
        Unknown
        """

    class Put(OptionDirection):
        """
        Put
        """

    class Call(OptionDirection):
        """
        Call
        """

class OptionExpiryCycleType:
    """
    Special expiration cycle of an option contract
    """

    class Unknown(OptionExpiryCycleType):
        """
        Unknown
        """

    class Monthly(OptionExpiryCycleType):
        """
        Standard monthly option
        """

    class Weekly(OptionExpiryCycleType):
        """
        Weekly option, expires weekly
        """

    class Quarterly(OptionExpiryCycleType):
        """
        Quarterly option, expires quarterly
        """

class OptionStandardAttr:
    """
    Whether an option contract is a legacy contract left over from a corporate
    action (e.g. a stock split or a merger)
    """

    class Unknown(OptionStandardAttr):
        """
        Unknown
        """

    class Normal(OptionStandardAttr):
        """
        A normal, active contract
        """

    class Old(OptionStandardAttr):
        """
        A legacy contract produced by a corporate action
        """

class OptionQuote:
    """
    Quote of option
    """

    symbol: str
    """
    Security code
    """

    last_done: Decimal
    """
    Latest price
    """

    prev_close: Decimal
    """
    Yesterday's close
    """

    open: Decimal
    """
    Open
    """

    high: Decimal
    """
    High
    """

    low: Decimal
    """
    Low
    """

    timestamp: datetime
    """
    Time of latest price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    trade_status: Type[TradeStatus]
    """
    Security trading status
    """

    implied_volatility: Decimal
    """
    Implied volatility
    """

    open_interest: int
    """
    Number of open positions
    """

    expiry_date: date
    """
    Exprity date
    """

    strike_price: Decimal
    """
    Strike price
    """

    contract_multiplier: Decimal
    """
    Contract multiplier
    """

    contract_type: Type[OptionType]
    """
    Option type
    """

    contract_size: Decimal
    """
    Contract size
    """

    direction: Type[OptionDirection]
    """
    Option direction
    """

    historical_volatility: Decimal
    """
    Underlying security historical volatility of the option
    """

    underlying_symbol: str
    """
    Underlying security symbol of the option
    """

class WarrantType:
    """
    Warrant type
    """

    class Unknown(WarrantType):
        """
        Unknown
        """

    class Call(WarrantType):
        """
        Call
        """

    class Put(WarrantType):
        """
        Put
        """

    class Bull(WarrantType):
        """
        Bull
        """

    class Bear(WarrantType):
        """
        Bear
        """

    class Inline(WarrantType):
        """
        Inline
        """

class WarrantQuote:
    """
    Quote of warrant
    """

    symbol: str
    """
    Security code
    """

    last_done: Decimal
    """
    Latest price
    """

    prev_close: Decimal
    """
    Yesterday's close
    """

    open: Decimal
    """
    Open
    """

    high: Decimal
    """
    High
    """

    low: Decimal
    """
    Low
    """

    timestamp: datetime
    """
    Time of latest price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    trade_status: Type[TradeStatus]
    """
    Security trading status
    """

    implied_volatility: Decimal
    """
    Implied volatility
    """

    expiry_date: date
    """
    Exprity date
    """

    last_trade_date: date
    """
    Last tradalbe date
    """

    outstanding_ratio: Decimal
    """
    Outstanding ratio
    """

    outstanding_quantity: int
    """
    Outstanding quantity
    """

    conversion_ratio: Decimal
    """
    Conversion ratio
    """

    category: Type[WarrantType]
    """
    Warrant type
    """

    strike_price: Decimal
    """
    Strike price
    """

    upper_strike_price: Decimal
    """
    Upper bound price
    """

    lower_strike_price: Decimal
    """
    Lower bound price
    """

    call_price: Decimal
    """
    Call price
    """

    underlying_symbol: str
    """
    Underlying security symbol of the warrant
    """

class Depth:
    """
    Depth
    """

    position: int
    """
    Position
    """

    price: Optional[Decimal]
    """
    Price
    """

    volume: int
    """
    Volume
    """

    order_num: int
    """
    Number of orders
    """

class SecurityDepth:
    """
    Security depth
    """

    asks: List[Depth]
    """
    Ask depth
    """

    bids: List[Depth]
    """
    Bid depth
    """

class Brokers:
    """
    Brokers
    """

    position: int
    """
    Position
    """

    broker_ids: List[int]
    """
    Broker IDs
    """

class SecurityBrokers:
    """
    Security brokers
    """

    ask_brokers: List[Brokers]
    """
    Ask brokers
    """

    bid_brokers: List[Brokers]
    """
    Bid brokers
    """

class ParticipantInfo:
    """
    Participant info
    """

    broker_ids: List[int]
    """
    Broker IDs
    """

    name_cn: str
    """
    Participant name (zh-CN)
    """

    name_en: str
    """
    Participant name (en)
    """

    name_hk: str
    """
    Participant name (zh-HK)
    """

class TradeDirection:
    """
    Trade direction
    """

    class Neutral(TradeDirection):
        """
        Neutral
        """

    class Down(TradeDirection):
        """
        Down
        """

    class Up(TradeDirection):
        """
        Up
        """

class TradeSession:
    """
    Trade session
    """

    class Intraday(TradeSession):
        """
        Intraday
        """

    class Pre(TradeSession):
        """
        Pre-Market
        """

    class Post(TradeSession):
        """
        Post-Market
        """

    class Overnight(TradeSession):
        """
        Overnight
        """

class Trade:
    """
    Trade
    """

    price: Decimal
    """
    Price
    """

    volume: int
    """
    Volume
    """

    timestamp: datetime
    """
    Time of trading
    """

    trade_type: str
    """
    Trade type

    HK

    - `*` - Overseas trade
    - `D` - Odd-lot trade
    - `M` - Non-direct off-exchange trade
    - `P` - Late trade (Off-exchange previous day)
    - `U` - Auction trade
    - `X` - Direct off-exchange trade
    - `Y` - Automatch internalized
    - `<empty string>` - Automatch normal

    US

    - `<empty string>` - Regular sale
    - `A` - Acquisition
    - `B` - Bunched trade
    - `D` - Distribution
    - `F` - Intermarket sweep
    - `G` - Bunched sold trades
    - `H` - Price variation trade
    - `I` - Odd lot trade
    - `K` - Rule 155 trde(NYSE MKT)
    - `M` - Market center close price
    - `P` - Prior reference price
    - `Q` - Market center open price
    - `S` - Split trade
    - `V` - Contingent trade
    - `W` - Average price trade
    - `X` - Cross trade
    - `1` - Stopped stock(Regular trade)
    """

    direction: Type[TradeDirection]
    """
    Trade direction
    """

    trade_session: Type[TradeSession]
    """
    Trade session
    """

class IntradayLine:
    """
    Intraday line
    """

    price: Decimal
    """
    Close price of the minute
    """

    timestamp: datetime
    """
    Start time of the minute
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    avg_price: Decimal
    """
    Average price
    """

class Candlestick:
    """
    Candlestick
    """

    close: Decimal
    """
    Close price
    """

    open: Decimal
    """
    Open price
    """

    low: Decimal
    """
    Low price
    """

    high: Decimal
    """
    High price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    timestamp: datetime
    """
    Timestamp
    """

    trade_session: TradeSession
    """
    Trade session
    """

class AdjustType:
    """
    Candlestick adjustment type
    """

    class NoAdjust(AdjustType):
        """
        Actual
        """

    class ForwardAdjust(AdjustType):
        """
        Adjust forward
        """

class Period:
    """
    Candlestick period
    """

    class Unknown(Period):
        """
        Unknown
        """

    class Min_1(Period):
        """
        One Minute
        """

    class Min_2(Period):
        """
        Two Minutes
        """

    class Min_3(Period):
        """
        Three Minutes
        """

    class Min_5(Period):
        """
        Five Minutes
        """

    class Min_10(Period):
        """
        Ten Minutes
        """

    class Min_15(Period):
        """
        Fifteen Minutes
        """

    class Min_20(Period):
        """
        Twenty Minutes
        """

    class Min_30(Period):
        """
        Thirty Minutes
        """

    class Min_45(Period):
        """
        Forty-Five Minutes
        """

    class Min_60(Period):
        """
        Sixty Minutes
        """

    class Min_120(Period):
        """
        Two Hours
        """

    class Min_180(Period):
        """
        Three Hours
        """

    class Min_240(Period):
        """
        Four Hours
        """

    class Day(Period):
        """
        Daily
        """

    class Week(Period):
        """
        Weekly
        """

    class Month(Period):
        """
        Monthly
        """

    class Quarter(Period):
        """
        Quarterly
        """

    class Year(Period):
        """
        Yearly
        """

class OptionChainContract:
    """
    A single option contract of an option chain

    Every contract is an independent entry: calls and puts are not paired, so a
    strike price that is listed on one side only yields a single entry.
    """

    symbol: str
    """
    Option contract code, in `ticker.region` format
    """

    expiry_date: date
    """
    Expiry date, in US Eastern time
    """

    strike_price: Decimal
    """
    Strike price
    """

    direction: OptionDirection
    """
    Contract direction
    """

    option_type: OptionExpiryCycleType
    """
    Special expiration cycle of the contract
    """

    standard_attr: OptionStandardAttr
    """
    Whether the contract is a legacy contract left over from a corporate action
    """

    days_to_expiry: int
    """
    Number of days remaining until the option expires, `0` on the expiry day
    and negative once expired
    """

class IssuerInfo:
    """
    Issuer info
    """

    issuer_id: int
    """
    Issuer ID
    """

    name_cn: str
    """
    Issuer name (zh-CN)
    """

    name_en: str
    """
    Issuer name (en)
    """

    name_hk: str
    """
    Issuer name (zh-HK)
    """

class WarrantStatus:
    """
    Warrant status
    """

    class Unknown(WarrantStatus):
        """
        Unknown
        """

    class Suspend(WarrantStatus):
        """
        Suspend
        """

    class PrepareList(WarrantStatus):
        """
        Prepare List
        """

    class Normal(WarrantStatus):
        """
        Normal
        """

class SortOrderType:
    """
    Sort order type
    """

    class Ascending(SortOrderType):
        """
        Ascending
        """

    class Descending(SortOrderType):
        """
        Descending
        """

class WarrantSortBy:
    """
    Warrant sort by
    """

    class LastDone(WarrantSortBy):
        """
        LastDone
        """

    class ChangeRate(WarrantSortBy):
        """
        Change rate
        """

    class ChangeValue(WarrantSortBy):
        """
        Change value
        """

    class Volume(WarrantSortBy):
        """
        Volume
        """

    class Turnover(WarrantSortBy):
        """
        Turnover
        """

    class ExpiryDate(WarrantSortBy):
        """
        Expiry date
        """

    class StrikePrice(WarrantSortBy):
        """
        Strike price
        """

    class UpperStrikePrice(WarrantSortBy):
        """
        Upper strike price
        """

    class LowerStrikePrice(WarrantSortBy):
        """
        Lower strike price
        """

    class OutstandingQuantity(WarrantSortBy):
        """
        Outstanding quantity
        """

    class OutstandingRatio(WarrantSortBy):
        """
        Outstanding ratio
        """

    class Premium(WarrantSortBy):
        """
        Premium
        """

    class ItmOtm(WarrantSortBy):
        """
        In/out of the bound
        """

    class ImpliedVolatility(WarrantSortBy):
        """
        Implied volatility
        """

    class Delta(WarrantSortBy):
        """
        Greek value delta
        """

    class CallPrice(WarrantSortBy):
        """
        Call price
        """

    class ToCallPrice(WarrantSortBy):
        """
        Price interval from the call price
        """

    class EffectiveLeverage(WarrantSortBy):
        """
        Effective leverage
        """

    class LeverageRatio(WarrantSortBy):
        """
        Leverage ratio
        """

    class ConversionRatio(WarrantSortBy):
        """
        Conversion ratio
        """

    class BalancePoint(WarrantSortBy):
        """
        Breakeven point
        """

    class Status(WarrantSortBy):
        """
        Status
        """

class FilterWarrantExpiryDate:
    """
    Filter warrant expiry date type
    """

    class LT_3(FilterWarrantExpiryDate):
        """
        Less than 3 months
        """

    class Between_3_6(FilterWarrantExpiryDate):
        """
        3 - 6 months
        """

    class Between_6_12(FilterWarrantExpiryDate):
        """
        6 - 12 months
        """

    class GT_12(FilterWarrantExpiryDate):
        """
        Greater than 12 months
        """

class FilterWarrantInOutBoundsType:
    """
    Filter warrant in/out of the bounds type
    """

    class In(FilterWarrantInOutBoundsType):
        """
        In bounds
        """

    class Out(FilterWarrantInOutBoundsType):
        """
        Out bounds
        """

class WarrantInfo:
    """
    Warrant info
    """

    symbol: str
    """
    Security code
    """

    warrant_type: Type[WarrantType]
    """
    Warrant type
    """

    name: str
    """
    Security name
    """

    last_done: Decimal
    """
    Latest price
    """

    change_rate: Decimal
    """
    Quote change rate
    """

    change_value: Decimal
    """
    Quote change
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    expiry_date: Optional[date]
    """
    Expiry date, or `None` if the server does not report an expiry date for
    this warrant
    """

    strike_price: Optional[Decimal]
    """
    Strike price
    """

    upper_strike_price: Optional[Decimal]
    """
    Upper strike price
    """

    lower_strike_price: Optional[Decimal]
    """
    Lower strike price
    """

    outstanding_qty: int
    """
    Outstanding quantity
    """

    outstanding_ratio: Decimal
    """
    Outstanding ratio
    """

    premium: Decimal
    """
    Premium
    """

    itm_otm: Optional[Decimal]
    """
    In/out of the bound
    """

    implied_volatility: Optional[Decimal]
    """
    Implied volatility
    """

    delta: Optional[Decimal]
    """
    Greek value delta
    """

    call_price: Optional[Decimal]
    """
    Call price
    """

    to_call_price: Optional[Decimal]
    """
    Price interval from the call price
    """

    effective_leverage: Optional[Decimal]
    """
    Effective leverage
    """

    leverage_ratio: Decimal
    """
    Leverage ratio
    """

    conversion_ratio: Optional[Decimal]
    """
    Conversion ratio
    """

    balance_point: Optional[Decimal]
    """
    Breakeven point
    """

    status: Type[WarrantStatus]
    """
    Status
    """

class TradingSessionInfo:
    """
    The information of trading session
    """

    begin_time: time
    """
    Being trading time
    """

    end_time: time
    """
    End trading time
    """

    trade_session: Type[TradeSession]
    """
    Trading sessions
    """

class MarketTradingSession:
    """
    Market trading session
    """

    market: Type[Market]
    """
    Market
    """

    trade_sessions: List[TradingSessionInfo]
    """
    Trading session
    """

class MarketTradingDays:
    trading_days: List[date]
    half_trading_days: List[date]

class CapitalFlowLine:
    """
    Capital flow line
    """

    inflow: Decimal
    """
    Inflow capital data
    """

    timestamp: datetime
    """
    Time
    """

class CapitalDistribution:
    """
    Capital distribution
    """

    large: Decimal
    """
    Large order
    """

    medium: Decimal
    """
    Medium order
    """

    small: Decimal
    """
    Small order
    """

class CapitalDistributionResponse:
    """
    Capital distribution response
    """

    timestamp: datetime
    """
    Time
    """

    capital_in: CapitalDistribution
    """
    Inflow capital data
    """

    capital_out: CapitalDistribution
    """
    Outflow capital data
    """

class WatchlistSecurity:
    """
    Watchlist security
    """

    symbol: str
    """
    Security symbol
    """

    market: Market
    """
    Market
    """

    name: str
    """
    Security name
    """

    watched_price: Optional[Decimal]
    """
    Watched price
    """

    watched_at: datetime
    """
    Watched time
    """

class WatchlistGroup:
    id: int
    """
    Group id
    """

    name: str
    """
    Group name
    """

    securities: List[WatchlistSecurity]
    """
    Securities
    """

class SecuritiesUpdateMode:
    """
    Securities update mode
    """

    class Add(SecuritiesUpdateMode):
        """
        Add securities
        """

    class Remove(SecuritiesUpdateMode):
        """
        Remove securities
        """

    class Replace(SecuritiesUpdateMode):
        """
        Replace securities
        """

class PinnedMode:
    """Pinned mode for watchlist securities."""

    class Add(PinnedMode):
        """Pin (add) securities to the top of the group"""

    class Remove(PinnedMode):
        """Unpin (remove) securities from the top of the group"""

class RealtimeQuote:
    """
    Real-time quote
    """

    symbol: str
    """
    Security code
    """

    last_done: Decimal
    """
    Latest price
    """

    open: Decimal
    """
    Open
    """

    high: Decimal
    """
    High
    """

    low: Decimal
    """
    Low
    """

    timestamp: datetime
    """
    Time of latest price
    """

    volume: int
    """
    Volume
    """

    turnover: Decimal
    """
    Turnover
    """

    trade_status: Type[TradeStatus]
    """
    Security trading status
    """

class Subscription:
    """
    Subscription
    """

    symbol: str
    """
    Security code
    """

    sub_types: List[Type[SubType]]
    """
    Subscription types
    """

    candlesticks: List[Type[Period]]
    """
    Candlesticks
    """

class CalcIndex:
    """
    Calc index
    """

    class LastDone(CalcIndex):
        """
        Latest price
        """

    class ChangeValue(CalcIndex):
        """
        Change value
        """

    class ChangeRate(CalcIndex):
        """
        Change rate
        """

    class Volume(CalcIndex):
        """
        Volume
        """

    class Turnover(CalcIndex):
        """
        Turnover
        """

    class YtdChangeRate(CalcIndex):
        """
        Year-to-date change ratio
        """

    class TurnoverRate(CalcIndex):
        """
        Turnover rate
        """

    class TotalMarketValue(CalcIndex):
        """
        Total market value
        """

    class CapitalFlow(CalcIndex):
        """
        Capital flow
        """

    class Amplitude(CalcIndex):
        """
        Amplitude
        """

    class VolumeRatio(CalcIndex):
        """
        Volume ratio
        """

    class PeTtmRatio(CalcIndex):
        """
        PE (TTM)
        """

    class PbRatio(CalcIndex):
        """
        PB
        """

    class DividendRatioTtm(CalcIndex):
        """
        Dividend ratio (TTM)
        """

    class FiveDayChangeRate(CalcIndex):
        """
        Five days change ratio
        """

    class TenDayChangeRate(CalcIndex):
        """
        Ten days change ratio
        """

    class HalfYearChangeRate(CalcIndex):
        """
        Half year change ratio
        """

    class FiveMinutesChangeRate(CalcIndex):
        """
        Five minutes change ratio
        """

    class ExpiryDate(CalcIndex):
        """
        Expiry date
        """

    class StrikePrice(CalcIndex):
        """
        Strike price
        """

    class UpperStrikePrice(CalcIndex):
        """
        Upper bound price
        """

    class LowerStrikePrice(CalcIndex):
        """
        Lower bound price
        """

    class OutstandingQty(CalcIndex):
        """
        Outstanding quantity
        """

    class OutstandingRatio(CalcIndex):
        """
        Outstanding ratio
        """

    class Premium(CalcIndex):
        """
        Premium
        """

    class ItmOtm(CalcIndex):
        """
        In/out of the bound
        """

    class ImpliedVolatility(CalcIndex):
        """
        Implied volatility
        """

    class WarrantDelta(CalcIndex):
        """
        Warrant delta
        """

    class CallPrice(CalcIndex):
        """
        Call price
        """

    class ToCallPrice(CalcIndex):
        """
        Price interval from the call price
        """

    class EffectiveLeverage(CalcIndex):
        """
        Effective leverage
        """

    class LeverageRatio(CalcIndex):
        """
        Leverage ratio
        """

    class ConversionRatio(CalcIndex):
        """
        Conversion ratio
        """

    class BalancePoint(CalcIndex):
        """
        Breakeven point
        """

    class OpenInterest(CalcIndex):
        """
        Open interest
        """

    class Delta(CalcIndex):
        """
        Delta
        """

    class Gamma(CalcIndex):
        """
        Gamma
        """

    class Theta(CalcIndex):
        """
        Theta
        """

    class Vega(CalcIndex):
        """
        Vega
        """

    class Rho(CalcIndex):
        """
        Rho
        """

class SecurityCalcIndex:
    """
    Security calc index response
    """

    symbol: str
    """
    Security symbol
    """

    last_done: Optional[Decimal]
    """
    Latest price
    """

    change_value: Optional[Decimal]
    """
    Change value
    """

    change_rate: Optional[Decimal]
    """
    Change ratio
    """

    volume: Optional[int]
    """
    Volume
    """

    turnover: Optional[Decimal]
    """
    Turnover
    """

    ytd_change_rate: Optional[Decimal]
    """
    Year-to-date change ratio
    """

    turnover_rate: Optional[Decimal]
    """
    turnover_rate
    """

    total_market_value: Optional[Decimal]
    """
    Total market value
    """

    capital_flow: Optional[Decimal]
    """
    Capital flow
    """

    amplitude: Optional[Decimal]
    """
    Amplitude
    """

    volume_ratio: Optional[Decimal]
    """
    Volume ratio
    """

    pe_ttm_ratio: Optional[Decimal]
    """
    PE (TTM)
    """

    pb_ratio: Optional[Decimal]
    """
    PB
    """

    dividend_ratio_ttm: Optional[Decimal]
    """
    Dividend ratio (TTM)
    """

    five_day_change_rate: Optional[Decimal]
    """
    Five days change ratio
    """

    ten_day_change_rate: Optional[Decimal]
    """
    Ten days change ratio
    """

    half_year_change_rate: Optional[Decimal]
    """
    Half year change ratio
    """

    five_minutes_change_rate: Optional[Decimal]
    """
    Five minutes change ratio
    """

    expiry_date: Optional[date]
    """
    Expiry date
    """

    strike_price: Optional[Decimal]
    """
    Strike price
    """

    upper_strike_price: Optional[Decimal]
    """
    Upper bound price
    """

    lower_strike_price: Optional[Decimal]
    """
    Lower bound price
    """

    outstanding_qty: Optional[int]
    """
    Outstanding quantity
    """

    outstanding_ratio: Optional[Decimal]
    """
    Outstanding ratio
    """

    premium: Optional[Decimal]
    """
    Premium
    """

    itm_otm: Optional[Decimal]
    """
    In/out of the bound
    """

    implied_volatility: Optional[Decimal]
    """
    Implied volatility
    """

    warrant_delta: Optional[Decimal]
    """
    Warrant delta
    """

    call_price: Optional[Decimal]
    """
    Call price
    """

    to_call_price: Optional[Decimal]
    """
    Price interval from the call price
    """

    effective_leverage: Optional[Decimal]
    """
    Effective leverage
    """

    leverage_ratio: Optional[Decimal]
    """
    Leverage ratio
    """

    conversion_ratio: Optional[Decimal]
    """
    Conversion ratio
    """

    balance_point: Optional[Decimal]
    """
    Breakeven point
    """

    open_interest: Optional[int]
    """
    Open interest
    """

    delta: Optional[Decimal]
    """
    Delta. Measures the expected change in option price for a $1 move in the
    underlying asset price.
    """

    gamma: Optional[Decimal]
    """
    Gamma. Measures the expected change in Delta for a $1 move in the
    underlying asset price.
    """

    theta: Optional[Decimal]
    """
    Theta. Measures the expected change in option price as one day passes; the
    raw value has been divided by 365 to convert to a daily value, representing
    the impact of one day's time decay on the option price.
    """

    vega: Optional[Decimal]
    """
    Vega. Measures the expected change in option price when implied volatility
    (IV) moves by 1 (i.e. 100%); divide the raw value by 100 to get the expected
    price change per 1% move in IV.
    """

    rho: Optional[Decimal]
    """
    Rho. Measures the expected change in option price when the risk-free
    interest rate moves by 1 (i.e. 100%); divide the raw value by 100 to get the
    expected price change per 1% move in the interest rate.
    """

class QuotePackageDetail:
    """
    Quote package detail
    """

    key: str
    """
    Key
    """

    name: str
    """
    Name
    """

    description: str
    """
    Description
    """

    start_at: datetime
    """
    Start time
    """

    end_at: datetime
    """
    End time
    """

class TradeSessions:
    """
    Trade sessions
    """

    class Intraday(TradeSessions):
        """
        Intraday
        """

    class All(TradeSessions):
        """
        All
        """

class FilingItem:
    """
    Filing item
    """

    id: str
    """
    Filing ID
    """

    title: str
    """
    Title
    """

    description: str
    """
    Description
    """

    file_name: str
    """
    File name
    """

    file_urls: List[str]
    """
    File URLs
    """

    published_at: datetime
    """
    Published time
    """

class MarketTemperature:
    """
    Market temperature
    """

    temperature: int
    """
    Temperature value
    """

    description: str
    """
    Temperature description
    """

    valuation: int
    """
    Market valuation
    """

    sentiment: int
    """
    Market sentiment
    """

    timestamp: datetime
    """
    Time
    """

class Granularity:
    """
    Data granularity
    """

    class Unknown(Granularity):
        """
        Unknown
        """

    class Daily(Granularity):
        """
        Daily
        """

    class Weekly(Granularity):
        """
        Weekly
        """

    class Monthly(Granularity):
        """
        Monthly
        """

class HistoryMarketTemperatureResponse:
    """
    History market temperature response
    """

    granularity: Type[Granularity]
    """
    Granularity
    """

    records: List[MarketTemperature]
    """
    Records
    """

class QuoteContext:
    """
    Quote context

    Args:
        config: Configuration object
    """

    def __init__(self, config: Config) -> None: ...
    def member_id(self) -> int:
        """
        Returns the member ID
        """

    def quote_level(self) -> str:
        """
        Returns the quote level
        """

    def quote_package_details(self) -> List[QuotePackageDetail]:
        """
        Returns the quote package details
        """

    def set_on_quote(self, callback: Callable[[str, PushQuote], None]) -> None:
        """
        Set quote callback, after receiving the quote data push, it will call back to this function.
        """

    def set_on_depth(self, callback: Callable[[str, PushDepth], None]) -> None:
        """
        Set depth callback, after receiving the depth data push, it will call back to this function.
        """

    def set_on_brokers(self, callback: Callable[[str, PushBrokers], None]) -> None:
        """
        Set brokers callback, after receiving the brokers data push, it will call back to this function.
        """

    def set_on_trades(self, callback: Callable[[str, PushTrades], None]) -> None:
        """
        Set trades callback, after receiving the trades data push, it will call back to this function.
        """

    def set_on_candlestick(
        self, callback: Callable[[str, PushCandlestick], None]
    ) -> None:
        """
        Set candlestick callback, after receiving the candlestick updated event, it will call back to this function.
        """

    def subscribe(self, symbols: List[str], sub_types: List[Type[SubType]]) -> None:
        """
        Subscribe

        Args:
            symbols: Security codes
            sub_types: Subscribe types

        Examples:
            ::

                from time import sleep
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType, PushQuote

                def on_quote(symbol: str, event: PushQuote):
                    print(symbol, event)

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)
                ctx.set_on_quote(on_quote)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                sleep(30)
        """

    def unsubscribe(self, symbols: List[str], sub_types: List[Type[SubType]]) -> None:
        """
        Unsubscribe

        Args:
            symbols: Security codes
            sub_types: Subscribe types

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType
                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                ctx.unsubscribe(["AAPL.US"], [SubType.Quote])
        """

    def subscribe_candlesticks(
        self,
        symbol: str,
        period: Type[Period],
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> List[Candlestick]:
        """
        Subscribe security candlesticks

        Args:
            symbol: Security code
            period: Period type
            trade_sessions: Trade sessions

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, PushCandlestick, TradeSessions
                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                def on_candlestick(symbol: str, event: PushCandlestick):
                    print(symbol, event)

                ctx.set_on_candlestick(on_candlestick)
                ctx.subscribe_candlesticks("700.HK", Period.Min_1, TradeSessions.Intraday)
                sleep(30)
        """

    def unsubscribe_candlesticks(self, symbol: str, period: Type[Period]) -> None:
        """
        Subscribe security candlesticks

        Args:
            symbol: Security code
            period: Period type
        """

    def subscriptions(self) -> List[Subscription]:
        """
        Get subscription information

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType
                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                resp = ctx.subscriptions()
                print(resp)
        """

    def static_info(self, symbols: List[str]) -> List[SecurityStaticInfo]:
        """
        Get basic information of securities

        Args:
            symbols: Security codes

        Returns:
            Security info list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.static_info(
                    ["700.HK", "AAPL.US", "TSLA.US", "NFLX.US"])
                print(resp)
        """

    def quote(self, symbols: List[str]) -> List[SecurityQuote]:
        """
        Get quote of securities

        Args:
            symbols: Security codes

        Returns:
            Security quote list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.quote(["700.HK", "AAPL.US", "TSLA.US", "NFLX.US"])
                print(resp)
        """

    def option_quote(self, symbols: List[str]) -> List[OptionQuote]:
        """
        Get quote of option securities

        Args:
            symbols: Security codes

        Returns:
            Option quote list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.option_quote(["AAPL230317P160000.US"])
                print(resp)
        """

    def warrant_quote(self, symbols: List[str]) -> List[WarrantQuote]:
        """
        Get quote of warrant securities

        Args:
            symbols: Security codes

        Returns:
            Warrant quote list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.warrant_quote(["21125.HK"])
                print(resp)
        """

    def depth(self, symbol: str) -> SecurityDepth:
        """
        Get security depth

        Args:
            symbol: Security code

        Returns:
            Security depth

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.depth("700.HK")
                print(resp)
        """

    def brokers(self, symbol: str) -> SecurityBrokers:
        """
        Get security brokers

        Args:
            symbol: Security code

        Returns:
            Security brokers

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.brokers("700.HK")
                print(resp)
        """

    def participants(self) -> List[ParticipantInfo]:
        """
        Get participants

        Returns:
            Participants

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.participants()
                print(resp)
        """

    def trades(self, symbol: str, count: int) -> List[Trade]:
        """
        Get security trades

        Args:
            symbol: Security code
            count: Count of trades (Maximum is `1000`)

        Returns:
            Trades

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.trades("700.HK", 10)
                print(resp)
        """

    def intraday(
        self, symbol: str, trade_sessions: Type[TradeSessions] = TradeSessions.Intraday
    ) -> List[IntradayLine]:
        """
        Get security intraday lines

        Args:
            symbol: Security code
            trade_sessions: Trade sessions

        Returns:
            Intraday lines

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, TradeSessions

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.intraday("700.HK", TradeSessions.Intraday)
                print(resp)
        """

    def candlesticks(
        self,
        symbol: str,
        period: Type[Period],
        count: int,
        adjust_type: Type[AdjustType],
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> List[Candlestick]:
        """
        Get security candlesticks

        Args:
            symbol: Security code
            period: Candlestick period
            count: Count of cancdlestick (Maximum is `1000`)
            adjust_type: Adjustment type
            trade_sessions: Trade sessions

        Returns:
            Candlesticks

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, Period, AdjustType, TradeSessions

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.candlesticks(
                    "700.HK", Period.Day, 10, AdjustType.NoAdjust, TradeSessions.Intraday)
                print(resp)
        """

    def history_candlesticks_by_offset(
        self,
        symbol: str,
        period: Type[Period],
        adjust_type: Type[AdjustType],
        forward: bool,
        count: int,
        time: Optional[datetime] = None,
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> List[Candlestick]:
        """
        Get security history candlesticks by offset

        Args:
            symbol: Security code
            period: Period type
            adjust_type: Adjust type
            forward: If `True`, query the latest from the specified time
            count: Count of candlesticks
            time: Datetime
            trade_sessions: Trade sessions
        """

    def history_candlesticks_by_date(
        self,
        symbol: str,
        period: Type[Period],
        adjust_type: Type[AdjustType],
        start: Optional[date],
        end: Optional[date],
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> List[Candlestick]:
        """
        Get security history candlesticks by date

        Args:
            symbol: Security code
            period: Period type
            adjust_type: Adjust type
            start: Start date
            end: End date
            trade_sessions: Trade sessions
        """

    def option_chain_expiry_date_list(self, symbol: str) -> List[date]:
        """
        Get option chain expiry date list

        Args:
            symbol: Security code

        Returns:
            Option chain expiry date list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.option_chain_expiry_date_list("AAPL.US")
                print(resp)
        """

    def option_chain_info_by_date(
        self, symbol: str, expiry_date: date, standard_only: bool = False
    ) -> List[OptionChainContract]:
        """
        Get the option contract list of an underlying security for a given
        expiry date

        Every contract is an independent entry: calls and puts are not paired,
        so a strike price that is listed on one side only yields a single
        entry.

        Args:
            symbol: Security code
            expiry_date: Expiry date
            standard_only: Whether to filter out the legacy contracts produced
                by corporate actions. `True` returns standard contracts only;
                `False` returns everything, including the contracts carrying a
                `standard_attr` of `Old`

        Returns:
            Option contract list

        Examples:
            ::

                from datetime import date
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.option_chain_info_by_date(
                    "AAPL.US", date(2023, 1, 20))
                print(resp)
        """

    def warrant_issuers(self) -> List[IssuerInfo]:
        """
        Get warrant issuers

        Returns:
            Warrant issuers

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.warrant_issuers()
                print(resp)
        """

    def warrant_list(
        self,
        symbol: str,
        sort_by: Type[WarrantSortBy],
        sort_order: Type[SortOrderType],
        warrant_type: Optional[List[Type[WarrantType]]] = None,
        issuer: Optional[List[int]] = None,
        expiry_date: Optional[List[Type[FilterWarrantExpiryDate]]] = None,
        price_type: Optional[List[Type[FilterWarrantInOutBoundsType]]] = None,
        status: Optional[List[Type[WarrantStatus]]] = None,
    ) -> List[WarrantInfo]:
        """
        Get warrant list

        Args:
            symbol: Security code
            sort_by: Sort by field
            sort_order: Sort order
            warrant_type: Filter by warrant type
            issuer: Filter by issuer
            expiry_date: Filter by expiry date
            price_type: Filter by price type
            status: Filter by status

        Returns:
            Warrant list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, WarrantSortBy, SortOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.warrant_list("700.HK", WarrantSortBy.LastDone, SortOrderType.Ascending)
                print(resp)
        """

    def trading_session(self) -> List[MarketTradingSession]:
        """
        Get trading session of the day

        Returns:
            Trading session of the day

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.trading_session()
                print(resp)
        """

    def trading_days(
        self, market: Type[Market], begin: date, end: date
    ) -> MarketTradingDays:
        """
        Get trading session of the day

        The interval must be less than one month, and only the most recent year is supported.

        Args:
            market: Market
            begin: Begin date
            end: End date

        Returns:
            Trading days

        Examples:
            ::

                from datetime import date
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, Market

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.trading_days(
                    Market.HK, date(2022, 1, 1), date(2022, 2, 1))
                print(resp)
        """

    def capital_flow(self, symbol: str) -> List[CapitalFlowLine]:
        """
        Get capital flow intraday

        Args:
            symbol: Security code

        Returns:
            Capital flow list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.capital_flow("700.HK")
                print(resp)
        """

    def capital_distribution(self, symbol: str) -> CapitalDistributionResponse:
        """
        Get capital distribution

        Args:
            symbol: Security code

        Returns:
            Capital distribution

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.capital_distribution("700.HK")
                print(resp)
        """

    def calc_indexes(
        self, symbols: List[str], indexes: List[Type[CalcIndex]]
    ) -> List[SecurityCalcIndex]:
        """
        Get calc indexes

        Args:
            symbols: Security codes
            indexes: Calc indexes

        Returns:
            Calc indexes of the symbols

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, CalcIndex

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.calc_indexes(["700.HK", "APPL.US"], [CalcIndex.LastDone, CalcIndex.ChangeRate])
                print(resp)
        """

    def watchlist(self) -> List[WatchlistGroup]:
        """
        Get watch list

        Returns:
            Watch list groups

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.watchlist()
                print(resp)
        """

    def create_watchlist_group(
        self, name: str, securities: Optional[List[str]] = None
    ) -> int:
        """
        Create watchlist group

        Args:
            name: Group name
            securities: Securities

        Returns:
            Group ID

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)
                group_id = ctx.create_watchlist_group(name = "Watchlist1", securities = ["700.HK", "AAPL.US"])
                print(group_id)
        """

    def delete_watchlist_group(self, id: int, purge: bool = False):
        """
        Delete watchlist group

        Args:
            id: Group ID
            purge: Move securities in this group to the default group

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)
                ctx.delete_watchlist_group(10086)
        """

    def update_watchlist_group(
        self,
        id: int,
        name: Optional[str] = None,
        securities: Optional[List[str]] = None,
        mode: Optional[Type[SecuritiesUpdateMode]] = None,
    ):
        """
        Update watchlist group

        Args:
            id: Group ID
            name: Group name
            securities: Securities

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SecuritiesUpdateMode

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)
                ctx.update_watchlist_group(10086, name = "Watchlist2", securities = ["700.HK", "AAPL.US"], SecuritiesUpdateMode.Replace)
        """

    def update_pinned(
        self,
        mode: Type[PinnedMode],
        symbols: List[str],
    ) -> None:
        """
        Pin or unpin watchlist securities.

        Args:
            mode: :class:`PinnedMode.Add` to pin, :class:`PinnedMode.Remove` to unpin
            symbols: List of security symbols to pin/unpin
        """

    def security_list(
        self,
        market: Type[Market],
        category: Optional[Type[SecurityListCategory]] = None,
    ) -> List[Security]:
        """
        Get security list

        Args:
            market: Market
            category: Security list category

        Returns:
            Security list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, Market, SecurityListCategory

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.security_list(Market.HK, SecurityListCategory.Overnight)
                print(resp)
        """

    def market_temperature(self, market: Type[Market]) -> MarketTemperature:
        """
        Get current market temperature

        Args:
            market: Market

        Returns:
            Market temperature

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, Market

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.market_temperature(Market.HK)
                print(resp)
        """

    def history_market_temperature(
        self, market: Type[Market], start_date: date, end_date: date
    ) -> HistoryMarketTemperatureResponse:
        """
        Get historical market temperature

        Args:
            market: Market
            start_date: Start date
            end_date: End date

        Returns:
            History market temperature

        Examples:
            ::

                from datetime import date
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, Market

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                resp = ctx.history_market_temperature(Market.HK, date(2023, 1, 1), date(2023, 1, 31))
                print(resp)
        """

    def realtime_quote(self, symbols: List[str]) -> List[RealtimeQuote]:
        """
        Get real-time quote

        Get real-time quotes of the subscribed symbols, it always returns the data in the local storage.

        Args:
            symbols: Security codes

        Returns:
            Quote list

        Examples:
            ::

                from time import sleep
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                sleep(5)
                resp = ctx.realtime_quote(["700.HK", "AAPL.US"])
                print(resp)
        """

    def realtime_depth(self, symbol: str) -> SecurityDepth:
        """
        Get real-time depth

        Get real-time depth of the subscribed symbols, it always returns the data in the local storage.

        Args:
            symbol: Security code

        Returns:
            Security depth

        Examples:
            ::

                from time import sleep
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Depth])
                sleep(5)
                resp = ctx.realtime_depth("700.HK")
                print(resp)
        """

    def realtime_brokers(self, symbol: str) -> SecurityBrokers:
        """
        Get real-time brokers

        Get real-time brokers of the subscribed symbols, it always returns the data in the local storage.

        Args:
            symbol: Security code

        Returns:
            Security brokers

        Examples:
            ::

                from time import sleep
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Brokers])
                sleep(5)
                resp = ctx.realtime_brokers("700.HK")
                print(resp)
        """

    def realtime_trades(self, symbol: str, count: int = 500) -> List[Trade]:
        """
        Get real-time trades

        Get real-time trades of the subscribed symbols, it always returns the data in the local storage.

        Args:
            symbol: Security code
            count: Count of trades

        Returns:
            Security trades

        Examples:
            ::

                from time import sleep
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, SubType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Trade])
                sleep(5)
                resp = ctx.realtime_trades("700.HK", 10)
                print(resp)
        """

    def realtime_candlesticks(
        self, symbol: str, period: Type[Period], count: int = 500
    ) -> List[Candlestick]:
        """
        Get real-time candlesticks

        Get Get real-time candlesticks of the subscribed symbols, it always returns the data in the local storage.

        Args:
            symbol: Security code
            period: Period type
            count: Count of candlesticks

        Returns:
            Security candlesticks

        Examples:
            ::

                from time import sleep
                from longbridge.openapi import OAuthBuilder, QuoteContext, Config, Period

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = QuoteContext(config)

                ctx.subscribe_candlesticks("AAPL.US", Period.Min_1)
                sleep(5)
                resp = ctx.realtime_candlesticks("AAPL.US", Period.Min_1, 10)
                print(resp)
        """

    def short_positions(
        self, symbol: str, count: int = 20
    ) -> ShortPositionsResponse:
        """
        Get short interest / position data for a US or HK security.

        Market is inferred from the symbol suffix: ``.HK`` → HK endpoint,
        otherwise US endpoint.

        Args:
            symbol: Security code (e.g. ``"700.HK"`` or ``"AAPL.US"``)
            count: Number of records (1–100, default 20)

        Returns:
            :class:`ShortPositionsResponse` with raw JSON data
        """

    def short_trades(
        self, symbol: str, count: int = 20
    ) -> ShortTradesResponse:
        """
        Get short trade records for a HK or US security.

        Market is inferred from the symbol suffix: ``.HK`` → HK endpoint,
        otherwise US endpoint.

        Args:
            symbol: Security code
            count: Number of records (1–100, default 20)

        Returns:
            :class:`ShortTradesResponse` with raw JSON data
        """

    def option_volume(self, symbol: str) -> "OptionVolumeStats":
        """Get real-time option call/put volume.

        Args:
            symbol: Underlying symbol, e.g. ``"AAPL.US"``

        Returns:
            :class:`OptionVolumeStats` with call and put volume strings
        """

    def option_volume_daily(
        self, symbol: str, timestamp: int = 0, count: int = 30
    ) -> "OptionVolumeDaily":
        """Get daily historical option volume.

        Args:
            symbol: Underlying symbol, e.g. ``"AAPL.US"``
            timestamp: Start timestamp (0 = most recent)
            count: Number of days to return (default 30)

        Returns:
            :class:`OptionVolumeDaily` containing a list of daily stats
        """

    def us_crypto_overview(self, symbol: str) -> "USCryptoOverview":
        """Get US cryptocurrency market overview. US token required.

        Args:
            symbol: Trading-pair symbol, e.g. ``"BTCUSD.BKKT"``

        Returns:
            :class:`USCryptoOverview`
        """
        ...

    def filings(self, symbol: str) -> List["FilingItem"]:
        """Get corporate filings for a security.

        Args:
            symbol: Security symbol, e.g. ``"AAPL.US"``

        Returns:
            List of :class:`FilingItem`
        """
        ...

class AsyncQuoteContext:
    """
    Async quote context for use with asyncio. Create via `AsyncQuoteContext.create(config)` and await inside asyncio.
    Callbacks (set_on_quote, set_on_depth, etc.) are set the same way as the sync QuoteContext; all I/O methods return awaitables.
    """

    @classmethod
    def create(
        cls: Type[AsyncQuoteContext], config: Config, loop_: Optional[Any] = None
    ) -> AsyncQuoteContext:
        """
        Create an async quote context.

        Args:
            config: Configuration object.
            loop_: Optional event loop; pass asyncio.get_running_loop() when using async callbacks.

        Returns:
            AsyncQuoteContext instance.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncQuoteContext

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.quote(["700.HK", "AAPL.US"])
                    print(resp)

                asyncio.run(main())
        """
        ...

    async def member_id(self) -> int:
        """Returns the member ID."""
        ...

    async def quote_level(self) -> str:
        """Returns the quote level."""
        ...

    async def quote_package_details(self) -> List[QuotePackageDetail]:
        """Returns the quote package details."""
        ...

    def set_on_quote(
        self,
        callback: Callable[[str, PushQuote], None]
        | Callable[[str, PushQuote], Coroutine[Any, Any, None]],
    ) -> None:
        """Set quote callback; called when quote push is received. Callback may be sync or async (async is scheduled on the event loop)."""
        ...

    def set_on_depth(
        self,
        callback: Callable[[str, PushDepth], None]
        | Callable[[str, PushDepth], Coroutine[Any, Any, None]],
    ) -> None:
        """Set depth callback; called when depth push is received. Callback may be sync or async (async is scheduled on the event loop)."""
        ...

    def set_on_brokers(
        self,
        callback: Callable[[str, PushBrokers], None]
        | Callable[[str, PushBrokers], Coroutine[Any, Any, None]],
    ) -> None:
        """Set brokers callback; called when brokers push is received. Callback may be sync or async (async is scheduled on the event loop)."""
        ...

    def set_on_trades(
        self,
        callback: Callable[[str, PushTrades], None]
        | Callable[[str, PushTrades], Coroutine[Any, Any, None]],
    ) -> None:
        """Set trades callback; called when trades push is received. Callback may be sync or async (async is scheduled on the event loop)."""
        ...

    def set_on_candlestick(
        self,
        callback: Callable[[str, PushCandlestick], None]
        | Callable[[str, PushCandlestick], Coroutine[Any, Any, None]],
    ) -> None:
        """Set candlestick callback; called when candlestick push is received. Callback may be sync or async (async is scheduled on the event loop)."""
        ...

    def subscribe(
        self, symbols: List[str], sub_types: List[Type[SubType]]
    ) -> Awaitable[None]:
        """
        Subscribe to symbols and sub types. Returns an awaitable; must be awaited in asyncio.

        Args:
            symbols: Security codes.
            sub_types: Subscribe types.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType, PushQuote

                def on_quote(symbol: str, event: PushQuote):
                    print(symbol, event)

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    ctx.set_on_quote(on_quote)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                    await asyncio.sleep(30)

                asyncio.run(main())
        """
        ...

    def unsubscribe(
        self, symbols: List[str], sub_types: List[Type[SubType]]
    ) -> Awaitable[None]:
        """
        Unsubscribe from symbols and sub types. Returns an awaitable.

        Args:
            symbols: Security codes.
            sub_types: Subscribe types.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                    await ctx.unsubscribe(["AAPL.US"], [SubType.Quote])

                asyncio.run(main())
        """
        ...

    def subscribe_candlesticks(
        self,
        symbol: str,
        period: Type[Period],
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> Awaitable[List[Candlestick]]:
        """
        Subscribe security candlesticks. Returns an awaitable that resolves to initial candlesticks.

        Args:
            symbol: Security code.
            period: Period type.
            trade_sessions: Trade sessions.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, (
                    AsyncQuoteContext,
                    Config,
                    Period,
                    PushCandlestick,
                    TradeSessions,
                )

                def on_candlestick(symbol: str, event: PushCandlestick):
                    print(symbol, event)

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    ctx.set_on_candlestick(on_candlestick)
                    await ctx.subscribe_candlesticks(
                        "700.HK",
                        Period.Min_1,
                        TradeSessions.Intraday,
                    )
                    await asyncio.sleep(30)

                asyncio.run(main())
        """
        ...

    def unsubscribe_candlesticks(
        self, symbol: str, period: Type[Period]
    ) -> Awaitable[None]:
        """
        Unsubscribe security candlesticks. Returns an awaitable.

        Args:
            symbol: Security code.
            period: Period type.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, (
                    AsyncQuoteContext,
                    Config,
                    Period,
                    TradeSessions,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe_candlesticks(
                        "700.HK",
                        Period.Min_1,
                        TradeSessions.Intraday,
                    )
                    await ctx.unsubscribe_candlesticks("700.HK", Period.Min_1)

                asyncio.run(main())
        """
        ...

    def subscriptions(self) -> Awaitable[List[Subscription]]:
        """
        Get subscription information. Returns an awaitable that resolves to subscription list.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                    resp = await ctx.subscriptions()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def static_info(self, symbols: List[str]) -> Awaitable[List[SecurityStaticInfo]]:
        """
        Get basic information of securities. Returns an awaitable that resolves to security info list.

        Args:
            symbols: Security codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.static_info(
                        ["700.HK", "AAPL.US", "TSLA.US", "NFLX.US"],
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def quote(self, symbols: List[str]) -> Awaitable[List[SecurityQuote]]:
        """
        Get quote of securities. Returns an awaitable that resolves to security quote list.

        Args:
            symbols: Security codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.quote(["700.HK", "AAPL.US", "TSLA.US", "NFLX.US"])
                    print(resp)

                asyncio.run(main())
        """
        ...

    def option_quote(self, symbols: List[str]) -> Awaitable[List[OptionQuote]]:
        """
        Get quote of option securities. Returns an awaitable that resolves to option quote list.

        Args:
            symbols: Security codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.option_quote(["AAPL230317P160000.US"])
                    print(resp)

                asyncio.run(main())
        """
        ...

    def warrant_quote(self, symbols: List[str]) -> Awaitable[List[WarrantQuote]]:
        """
        Get quote of warrant securities. Returns an awaitable that resolves to warrant quote list.

        Args:
            symbols: Security codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.warrant_quote(["21125.HK"])
                    print(resp)

                asyncio.run(main())
        """
        ...

    def depth(self, symbol: str) -> Awaitable[SecurityDepth]:
        """
        Get security depth. Returns an awaitable that resolves to security depth.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.depth("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def brokers(self, symbol: str) -> Awaitable[SecurityBrokers]:
        """
        Get security brokers. Returns an awaitable that resolves to security brokers.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.brokers("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def participants(self) -> Awaitable[List[ParticipantInfo]]:
        """
        Get participants. Returns an awaitable that resolves to participant list.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.participants()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def trades(self, symbol: str, count: int) -> Awaitable[List[Trade]]:
        """
        Get security trades. Returns an awaitable that resolves to trades list (max count 1000).

        Args:
            symbol: Security code.
            count: Count of trades.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.trades("700.HK", 10)
                    print(resp)

                asyncio.run(main())
        """
        ...

    def intraday(
        self, symbol: str, trade_sessions: Type[TradeSessions] = TradeSessions.Intraday
    ) -> Awaitable[List[IntradayLine]]:
        """
        Get security intraday lines. Returns an awaitable that resolves to intraday line list.

        Args:
            symbol: Security code.
            trade_sessions: Trade sessions.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, TradeSessions

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.intraday("700.HK", TradeSessions.Intraday)
                    print(resp)

                asyncio.run(main())
        """
        ...

    def candlesticks(
        self,
        symbol: str,
        period: Type[Period],
        count: int,
        adjust_type: Type[AdjustType],
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> Awaitable[List[Candlestick]]:
        """
        Get security candlesticks. Returns an awaitable that resolves to candlesticks list (max count 1000).

        Args:
            symbol: Security code.
            period: Candlestick period.
            count: Count of candlesticks.
            adjust_type: Adjustment type.
            trade_sessions: Trade sessions.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, (
                    AsyncQuoteContext,
                    Config,
                    Period,
                    AdjustType,
                    TradeSessions,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.candlesticks(
                        "700.HK",
                        Period.Day,
                        10,
                        AdjustType.NoAdjust,
                        TradeSessions.Intraday,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def history_candlesticks_by_offset(
        self,
        symbol: str,
        period: Type[Period],
        adjust_type: Type[AdjustType],
        forward: bool,
        count: int,
        time: Optional[datetime] = None,
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> Awaitable[List[Candlestick]]:
        """
        Get security history candlesticks by offset. Returns an awaitable that resolves to candlesticks list.

        Args:
            symbol: Security code.
            period: Period type.
            adjust_type: Adjust type.
            forward: If True, query the latest from the specified time.
            count: Count of candlesticks.
            time: Datetime.
            trade_sessions: Trade sessions.

        Examples:
            ::

                import asyncio
                import datetime
                from longbridge.openapi import OAuthBuilder, (
                    AsyncQuoteContext,
                    Config,
                    Period,
                    AdjustType,
                    TradeSessions,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.history_candlesticks_by_offset(
                        "700.HK",
                        Period.Day,
                        AdjustType.NoAdjust,
                        False,
                        10,
                        datetime.datetime(2023, 8, 18),
                        TradeSessions.Intraday,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def history_candlesticks_by_date(
        self,
        symbol: str,
        period: Type[Period],
        adjust_type: Type[AdjustType],
        start: Optional[date],
        end: Optional[date],
        trade_sessions: Type[TradeSessions] = TradeSessions.Intraday,
    ) -> Awaitable[List[Candlestick]]:
        """
        Get security history candlesticks by date. Returns an awaitable that resolves to candlesticks list.

        Args:
            symbol: Security code.
            period: Period type.
            adjust_type: Adjust type.
            start: Start date.
            end: End date.
            trade_sessions: Trade sessions.

        Examples:
            ::

                import asyncio
                import datetime
                from longbridge.openapi import OAuthBuilder, (
                    AsyncQuoteContext,
                    Config,
                    Period,
                    AdjustType,
                    TradeSessions,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.history_candlesticks_by_date(
                        "700.HK",
                        Period.Day,
                        AdjustType.NoAdjust,
                        datetime.date(2022, 5, 5),
                        datetime.date(2022, 6, 23),
                        TradeSessions.Intraday,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def option_chain_expiry_date_list(self, symbol: str) -> Awaitable[List[date]]:
        """
        Get option chain expiry date list. Returns an awaitable that resolves to date list.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.option_chain_expiry_date_list("AAPL.US")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def option_chain_info_by_date(
        self, symbol: str, expiry_date: date, standard_only: bool = False
    ) -> Awaitable[List[OptionChainContract]]:
        """
        Get the option contract list of an underlying security for a given
        expiry date. Returns an awaitable that resolves to the option contract
        list.

        Every contract is an independent entry: calls and puts are not paired,
        so a strike price that is listed on one side only yields a single
        entry.

        Args:
            symbol: Security code.
            expiry_date: Expiry date.
            standard_only: Whether to filter out the legacy contracts produced
                by corporate actions. `True` returns standard contracts only;
                `False` returns everything, including the contracts carrying a
                `standard_attr` of `Old`.

        Examples:
            ::

                import asyncio
                from datetime import date
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.option_chain_info_by_date(
                        "AAPL.US",
                        date(2023, 1, 20),
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def warrant_issuers(self) -> Awaitable[List[IssuerInfo]]:
        """
        Get warrant issuers. Returns an awaitable that resolves to issuer list.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.warrant_issuers()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def warrant_list(
        self,
        symbol: str,
        sort_by: Type[WarrantSortBy],
        sort_order: Type[SortOrderType],
        warrant_type: Optional[List[Type[WarrantType]]] = None,
        issuer: Optional[List[int]] = None,
        expiry_date: Optional[List[Type[FilterWarrantExpiryDate]]] = None,
        price_type: Optional[List[Type[FilterWarrantInOutBoundsType]]] = None,
        status: Optional[List[Type[WarrantStatus]]] = None,
    ) -> Awaitable[List[WarrantInfo]]:
        """
        Get warrant list with optional filters. Returns an awaitable that resolves to warrant info list.

        Args:
            symbol: Security code.
            sort_by: Sort by field.
            sort_order: Sort order.
            warrant_type: Filter by warrant type.
            issuer: Filter by issuer.
            expiry_date: Filter by expiry date.
            price_type: Filter by price type.
            status: Filter by status.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, (
                    AsyncQuoteContext,
                    Config,
                    WarrantSortBy,
                    SortOrderType,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.warrant_list(
                        "700.HK",
                        WarrantSortBy.LastDone,
                        SortOrderType.Ascending,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def trading_session(self) -> Awaitable[List[MarketTradingSession]]:
        """
        Get trading session of the day. Returns an awaitable that resolves to market trading session list.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.trading_session()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def trading_days(
        self, market: Type[Market], begin: date, end: date
    ) -> Awaitable[MarketTradingDays]:
        """
        Get trading days in the given market and date range. Returns an awaitable (interval must be less than one month).

        Args:
            market: Market.
            begin: Begin date.
            end: End date.

        Examples:
            ::

                import asyncio
                from datetime import date
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, Market

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.trading_days(
                        Market.HK,
                        date(2022, 1, 1),
                        date(2022, 2, 1),
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def capital_flow(self, symbol: str) -> Awaitable[List[CapitalFlowLine]]:
        """
        Get capital flow intraday. Returns an awaitable that resolves to capital flow line list.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.capital_flow("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def capital_distribution(
        self, symbol: str
    ) -> Awaitable[CapitalDistributionResponse]:
        """
        Get capital distribution. Returns an awaitable that resolves to capital distribution response.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.capital_distribution("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def calc_indexes(
        self, symbols: List[str], indexes: List[Type[CalcIndex]]
    ) -> Awaitable[List[SecurityCalcIndex]]:
        """
        Get calc indexes for symbols. Returns an awaitable that resolves to security calc index list.

        Args:
            symbols: Security codes.
            indexes: Calc indexes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, CalcIndex

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.calc_indexes(
                        ["700.HK", "APPL.US"],
                        [CalcIndex.LastDone, CalcIndex.ChangeRate],
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def watchlist(self) -> Awaitable[List[WatchlistGroup]]:
        """
        Get watch list. Returns an awaitable that resolves to watchlist group list.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.watchlist()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def create_watchlist_group(
        self, name: str, securities: Optional[List[str]] = None
    ) -> Awaitable[int]:
        """
        Create watchlist group. Returns an awaitable that resolves to group ID.

        Args:
            name: Group name.
            securities: Securities.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    group_id = await ctx.create_watchlist_group(
                        name="Watchlist1",
                        securities=["700.HK", "AAPL.US"],
                    )
                    print(group_id)

                asyncio.run(main())
        """
        ...

    def delete_watchlist_group(self, id: int, purge: bool = False) -> Awaitable[None]:
        """
        Delete watchlist group. Returns an awaitable.

        Args:
            id: Group ID.
            purge: Move securities in this group to the default group.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.delete_watchlist_group(10086)

                asyncio.run(main())
        """
        ...

    def update_watchlist_group(
        self,
        id: int,
        name: Optional[str] = None,
        securities: Optional[List[str]] = None,
        mode: Optional[Type[SecuritiesUpdateMode]] = None,
    ) -> Awaitable[None]:
        """
        Update watchlist group. Returns an awaitable.

        Args:
            id: Group ID.
            name: Group name.
            securities: Securities.
            mode: Securities update mode.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SecuritiesUpdateMode

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.update_watchlist_group(
                        10086,
                        name="Watchlist2",
                        securities=["700.HK", "AAPL.US"],
                        mode=SecuritiesUpdateMode.Replace,
                    )

                asyncio.run(main())
        """
        ...

    def update_pinned(
        self,
        mode: Type[PinnedMode],
        symbols: List[str],
    ) -> Awaitable[None]:
        """
        Pin or unpin watchlist securities. Returns an awaitable.

        Args:
            mode: :class:`PinnedMode.Add` to pin, :class:`PinnedMode.Remove` to unpin
            symbols: List of security symbols to pin/unpin
        """
        ...

    def security_list(
        self,
        market: Type[Market],
        category: Optional[Type[SecurityListCategory]] = None,
    ) -> Awaitable[List[Security]]:
        """
        Get security list. Returns an awaitable that resolves to security list.

        Args:
            market: Market.
            category: Security list category.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, Market, SecurityListCategory

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.security_list(
                        Market.HK,
                        SecurityListCategory.Overnight,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def market_temperature(self, market: Type[Market]) -> Awaitable[MarketTemperature]:
        """
        Get current market temperature. Returns an awaitable that resolves to market temperature.

        Args:
            market: Market.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, Market

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.market_temperature(Market.HK)
                    print(resp)

                asyncio.run(main())
        """
        ...

    def history_market_temperature(
        self, market: Type[Market], start_date: date, end_date: date
    ) -> Awaitable[HistoryMarketTemperatureResponse]:
        """
        Get historical market temperature. Returns an awaitable that resolves to history market temperature response.

        Args:
            market: Market.
            start_date: Start date.
            end_date: End date.

        Examples:
            ::

                import asyncio
                import datetime
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, Market

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    resp = await ctx.history_market_temperature(
                        Market.HK,
                        datetime.date(2023, 1, 1),
                        datetime.date(2023, 1, 31),
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def realtime_quote(self, symbols: List[str]) -> Awaitable[List[RealtimeQuote]]:
        """
        Get real-time quote of subscribed symbols from local storage. Returns an awaitable that resolves to realtime quote list.

        Args:
            symbols: Security codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Quote])
                    await asyncio.sleep(5)
                    resp = await ctx.realtime_quote(["700.HK", "AAPL.US"])
                    print(resp)

                asyncio.run(main())
        """
        ...

    def realtime_depth(self, symbol: str) -> Awaitable[SecurityDepth]:
        """
        Get real-time depth of subscribed symbol from local storage. Returns an awaitable that resolves to security depth.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Depth])
                    await asyncio.sleep(5)
                    resp = await ctx.realtime_depth("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def realtime_brokers(self, symbol: str) -> Awaitable[SecurityBrokers]:
        """
        Get real-time brokers of subscribed symbol from local storage. Returns an awaitable that resolves to security brokers.

        Args:
            symbol: Security code.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Brokers])
                    await asyncio.sleep(5)
                    resp = await ctx.realtime_brokers("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def realtime_trades(self, symbol: str, count: int = 500) -> Awaitable[List[Trade]]:
        """
        Get real-time trades of subscribed symbol from local storage. Returns an awaitable that resolves to trade list.

        Args:
            symbol: Security code.
            count: Count of trades.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, SubType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe(["700.HK", "AAPL.US"], [SubType.Trade])
                    await asyncio.sleep(5)
                    resp = await ctx.realtime_trades("700.HK", 10)
                    print(resp)

                asyncio.run(main())
        """
        ...

    def realtime_candlesticks(
        self, symbol: str, period: Type[Period], count: int = 500
    ) -> Awaitable[List[Candlestick]]:
        """
        Get real-time candlesticks of subscribed symbol from local storage. Returns an awaitable that resolves to candlestick list.

        Args:
            symbol: Security code.
            period: Period type.
            count: Count of candlesticks.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncQuoteContext, Config, Period

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncQuoteContext.create(config)
                    await ctx.subscribe_candlesticks(
                        "AAPL.US",
                        Period.Min_1,
                    )
                    await asyncio.sleep(5)
                    resp = await ctx.realtime_candlesticks(
                        "AAPL.US",
                        Period.Min_1,
                        10,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def short_positions(
        self, symbol: str, count: int = 20
    ) -> Awaitable[ShortPositionsResponse]:
        """
        Get short interest / position data for a US or HK security. Returns awaitable.

        Market is inferred from the symbol suffix: ``.HK`` → HK endpoint,
        otherwise US endpoint.

        Args:
            symbol: Security code
            count: Number of records (1–100, default 20)

        Returns:
            Awaitable resolving to :class:`ShortPositionsResponse`
        """
        ...

    def short_trades(
        self, symbol: str, count: int = 20
    ) -> Awaitable[ShortTradesResponse]:
        """
        Get short trade records for a HK or US security. Returns awaitable.

        Market is inferred from the symbol suffix: ``.HK`` → HK endpoint,
        otherwise US endpoint.

        Args:
            symbol: Security code
            count: Number of records (1–100, default 20)

        Returns:
            Awaitable resolving to :class:`ShortTradesResponse`
        """
        ...

    def us_crypto_overview(self, symbol: str) -> "Awaitable[USCryptoOverview]":
        """Get US cryptocurrency market overview. US token required. Returns awaitable.

        Args:
            symbol: Trading-pair symbol, e.g. ``"BTCUSD.BKKT"``

        Returns:
            Awaitable resolving to :class:`USCryptoOverview`
        """
        ...

    async def filings(self, symbol: str) -> List["FilingItem"]:
        """Get corporate filings for a security.

        Args:
            symbol: Security symbol, e.g. ``"AAPL.US"``

        Returns:
            List of :class:`FilingItem`
        """
        ...

class OrderSide:
    """
    Order side
    """

    class Unknown(OrderSide):
        """
        Unknown
        """

    class Buy(OrderSide):
        """
        Buy
        """

    class Sell(OrderSide):
        """
        Sell
        """

class OrderType:
    """
    Order type
    """

    class Unknown(OrderType):
        """
        Unknown
        """

    class LO(OrderType):
        """
        Limit Order
        """

    class ELO(OrderType):
        """
        Enhanced Limit Order
        """

    class MO(OrderType):
        """
        Market Order
        """

    class AO(OrderType):
        """
        At-auction Order
        """

    class ALO(OrderType):
        """
        At-auction Limit Order
        """

    class ODD(OrderType):
        """
        Odd Lots
        """

    class LIT(OrderType):
        """
        Limit If Touched
        """

    class MIT(OrderType):
        """
        Market If Touched
        """

    class TSLPAMT(OrderType):
        """
        Trailing Limit If Touched (Trailing Amount)
        """

    class TSLPPCT(OrderType):
        """
        Trailing Limit If Touched (Trailing Percent)
        """

    class TSMAMT(OrderType):
        """
        Trailing Market If Touched (Trailing Amount)
        """

    class TSMPCT(OrderType):
        """
        Trailing Market If Touched (Trailing Percent)
        """

    class SLO(OrderType):
        """
        Special Limit Order
        """

class OrderStatus:
    """
    Order status
    """

    class Unknown(OrderStatus):
        """
        Unknown
        """

    class NotReported(OrderStatus):
        """
        Not reported
        """

    class ReplacedNotReported(OrderStatus):
        """
        Not reported (Replaced Order)
        """

    class ProtectedNotReported(OrderStatus):
        """
        Not reported (Protected Order)
        """

    class VarietiesNotReported(OrderStatus):
        """
        Not reported (Conditional Order)
        """

    class Filled(OrderStatus):
        """
        Filled
        """

    class WaitToNew(OrderStatus):
        """
        Wait To New
        """

    class New(OrderStatus):
        """
        New
        """

    class WaitToReplace(OrderStatus):
        """
        Wait To Replace
        """

    class PendingReplace(OrderStatus):
        """
        Pending Replace
        """

    class Replaced(OrderStatus):
        """
        Replaced
        """

    class PartialFilled(OrderStatus):
        """
        Partial Filled
        """

    class WaitToCancel(OrderStatus):
        """
        Wait To Cancel
        """

    class PendingCancel(OrderStatus):
        """
        Pending Cancel
        """

    class Rejected(OrderStatus):
        """
        Rejected
        """

    class Canceled(OrderStatus):
        """
        Canceled
        """

    class Expired(OrderStatus):
        """
        ExpiredStatus
        """

    class PartialWithdrawal(OrderStatus):
        """
        PartialWithdrawal
        """

    class DelayedNotReported(OrderStatus):
        """
        Monitoring (Time-Conditional Order)
        """

class OrderTag:
    """
    Order tag
    """

    class Unknown(OrderTag):
        """
        Unknown
        """

    class Normal(OrderTag):
        """
        Normal Order
        """

    class LongTerm(OrderTag):
        """
        Long term Order
        """

    class Grey(OrderTag):
        """
        Grey Order
        """

class TriggerStatus:
    """
    Trigger status
    """

    class Unknown(TriggerStatus):
        """
        Unknown
        """

    class Deactive(TriggerStatus):
        """
        Deactive
        """

    class Active(TriggerStatus):
        """
        Active
        """

    class Released(TriggerStatus):
        """
        Released
        """

class Execution:
    """
    Execution
    """

    order_id: str
    """
    Order ID
    """

    trade_id: str
    """
    Execution ID
    """

    symbol: str
    """
    Security code
    """

    trade_done_at: datetime
    """
    Trade done time
    """

    quantity: Decimal
    """
    Executed quantity
    """

    price: Decimal
    """
    Executed price
    """

    side: OrderSide
    """
    Order side. `Unknown` when the response omits it (Longbridge US `/v1/trade/execution/history`)
    """

class AllExecutionsResponse:
    """
    Response for get all executions request
    """

    has_more: bool
    """
    Has more records
    """

    trades: List[Execution]
    """
    Execution list
    """

class PushGridOrderChanged:
    """
    Grid order changed push event
    """

    order_id: str
    """Grid master order ID"""

    status: str
    """Order status"""

    symbol: str
    """Security symbol (e.g. ``700.HK``)"""

    suspend_reason: str
    """Suspend reason, if any"""

    submitted_base_price: str
    """Submitted base price"""

    current_base_price: str
    """Current base price"""

    upper_limit_price: str
    """Upper price bound"""

    lower_limit_price: str
    """Lower price bound"""

    trigger_price_type: int
    """Trigger price type"""

    trigger_quantity: str
    """Quantity per trigger"""

    settlement_currency: str
    """Settlement currency"""

    time_in_force: int
    """Time in force (``0`` = Day, ``1`` = GTC, ``6`` = GTD)"""

    rth: int
    """Regular trading hours flag"""

    grid_order_type_up: str
    """Sell-side order type when depth is 0"""

    grid_order_type_down: str
    """Buy-side order type when depth is 0"""

class PushOrderChanged:
    """
    Order changed message
    """

    side: Type[OrderSide]
    """
    Order side
    """

    stock_name: str
    """
    Stock name
    """

    submitted_quantity: Decimal
    """
    Submitted quantity
    """

    symbol: str
    """
    Order symbol
    """

    order_type: Type[OrderType]
    """
    Order type
    """

    submitted_price: Decimal
    """
    Submitted price
    """

    executed_quantity: Decimal
    """
    Executed quantity
    """

    executed_price: Optional[Decimal]
    """
    Executed price
    """

    order_id: str
    """
    Order ID
    """

    currency: str
    """
    Currency
    """

    status: Type[OrderStatus]
    """
    Order status
    """

    submitted_at: datetime
    """
    Submitted time
    """

    updated_at: datetime
    """
    Last updated time
    """

    trigger_price: Optional[Decimal]
    """
    Order trigger price
    """

    msg: str
    """
    Rejected message or remark
    """

    tag: Type[OrderTag]
    """
    Order tag
    """

    trigger_status: Optional[Type[TriggerStatus]]
    """
    Conditional order trigger status
    """

    trigger_at: Optional[datetime]
    """
    Conditional order trigger time
    """

    trailing_amount: Optional[Decimal]
    """
    Trailing amount
    """

    trailing_percent: Optional[Decimal]
    """
    Trailing percent
    """

    limit_offset: Optional[Decimal]
    """
    Limit offset amount
    """

    account_no: str
    """
    Account no
    """

    last_share: Optional[Decimal]
    """
    Last share
    """

    last_price: Optional[Decimal]
    """
    Last price
    """

    remark: str
    """
    Remark message
    """

    multi_leg: Optional[MultiLegInfo]
    """
    Multi-leg strategy information (only present for multi-leg option
    combination orders)
    """

class TimeInForceType:
    """
    Time in force type
    """

    class Unknown(TimeInForceType):
        """
        Unknown
        """

    class Day(TimeInForceType):
        """
        Day Order
        """

    class GoodTilCanceled(TimeInForceType):
        """
        Good Til Canceled Order
        """

    class GoodTilDate(TimeInForceType):
        """
        Good Til Date Order
        """

class OutsideRTH:
    """
    Enable or disable outside regular trading hours
    """

    class Unknown(OutsideRTH):
        """
        Unknown
        """

    class RTHOnly(OutsideRTH):
        """
        Regular trading hour only
        """

    class AnyTime(OutsideRTH):
        """
        Any time
        """

    class Overnight(OutsideRTH):
        """
        Overnight
        """

    class OptionPreMarket(OutsideRTH):
        """
        Option pre-market
        """

    class PreMarketAndOvernight(OutsideRTH):
        """
        Option pre-market and overnight
        """

class AttachedOrderType:
    """
    Attached order type
    """

    class Unknown(AttachedOrderType):
        """
        Unknown
        """

    class ProfitTaker(AttachedOrderType):
        """
        Take profit
        """

    class StopLoss(AttachedOrderType):
        """
        Stop loss
        """

    class Bracket(AttachedOrderType):
        """
        Bracket order
        """

class AttachedOrderDetail:
    """
    Attached order detail
    """

    order_id: str
    """
    Order ID
    """

    attached_type_display: Type[AttachedOrderType]
    """
    Attached type display (1=take-profit, 2=stop-loss)
    """

    trigger_price: Optional[Decimal]
    """
    Trigger price
    """

    quantity: Decimal
    """
    Quantity
    """

    executed_qty: Decimal
    """
    Executed quantity
    """

    status: Type[OrderStatus]
    """
    Order status
    """

    updated_at: datetime
    """
    Last updated time
    """

    withdrawn: bool
    """
    Withdrawn
    """

    gtd: Optional[date]
    """
    Good till date
    """

    time_in_force: Type[TimeInForceType]
    """
    Time in force type
    """

    counter_id: str
    """
    Counter ID
    """

    trigger_status: Optional[Type[TriggerStatus]]
    """
    Trigger status
    """

    executed_amount: Decimal
    """
    Executed amount
    """

    tag: Type[OrderTag]
    """
    Tag
    """

    submitted_at: datetime
    """
    Submitted time
    """

    executed_price: Optional[Decimal]
    """
    Executed price
    """

    force_only_rth: Optional[Type[OutsideRTH]]
    """
    Enable or disable outside regular trading hours (force only)
    """

    reviewed: bool
    """
    Reviewed
    """

    activate_order_type: Type[OrderType]
    """
    Activate order type
    """

    activate_rth: Optional[Type[OutsideRTH]]
    """
    Activate RTH
    """

    submit_price: Optional[Decimal]
    """
    Submit price
    """

    limit_depth_level: Optional[int]
    """
    Bid/ask depth level of the limit order submitted price
    """

class SubmitAttachedParams:
    """
    Submit attached order parameters

    ``profit_taker_depth_level`` / ``stop_loss_depth_level`` set the bid/ask
    depth level for the take-profit / stop-loss limit order submitted price,
    valid when ``activate_order_type`` is ``LIT``.
    """

    def __init__(
        self,
        attached_order_type: Type[AttachedOrderType],
        *,
        profit_taker_price: Optional[Decimal] = None,
        stop_loss_price: Optional[Decimal] = None,
        time_in_force: Optional[Type[TimeInForceType]] = None,
        expire_time: Optional[int] = None,
        activate_order_type: Optional[Type[OrderType]] = None,
        profit_taker_submit_price: Optional[Decimal] = None,
        stop_loss_submit_price: Optional[Decimal] = None,
        activate_rth: Optional[Type[OutsideRTH]] = None,
        profit_taker_depth_level: Optional[int] = None,
        stop_loss_depth_level: Optional[int] = None,
    ) -> None: ...

class ReplaceAttachedParams:
    """
    Replace attached order parameters

    ``profit_taker_depth_level`` / ``stop_loss_depth_level`` set the bid/ask
    depth level for the take-profit / stop-loss limit order submitted price,
    valid when ``activate_order_type`` is ``LIT``.
    """

    def __init__(
        self,
        attached_order_type: Type[AttachedOrderType],
        *,
        profit_taker_price: Optional[Decimal] = None,
        stop_loss_price: Optional[Decimal] = None,
        time_in_force: Optional[Type[TimeInForceType]] = None,
        expire_time: Optional[int] = None,
        activate_order_type: Optional[Type[OrderType]] = None,
        profit_taker_submit_price: Optional[Decimal] = None,
        stop_loss_submit_price: Optional[Decimal] = None,
        activate_rth: Optional[Type[OutsideRTH]] = None,
        profit_taker_id: Optional[int] = None,
        stop_loss_id: Optional[int] = None,
        cancel_all_attached: Optional[bool] = None,
        main_id: Optional[int] = None,
        quantity: Optional[Decimal] = None,
        market_price: Optional[Decimal] = None,
        profit_taker_depth_level: Optional[int] = None,
        stop_loss_depth_level: Optional[int] = None,
    ) -> None: ...

class MultiLegStrategy:
    """
    Multi-leg strategy
    """

    class Unknown(MultiLegStrategy):
        """
        Unknown
        """

    class CoveredCall(MultiLegStrategy):
        """
        Covered call (covered stock)
        """

    class CoveredPut(MultiLegStrategy):
        """
        Covered put (covered stock)
        """

    class VerticalCallSpread(MultiLegStrategy):
        """
        Vertical call spread
        """

    class VerticalPutSpread(MultiLegStrategy):
        """
        Vertical put spread
        """

    class Collar(MultiLegStrategy):
        """
        Collar
        """

    class Straddle(MultiLegStrategy):
        """
        Straddle
        """

    class Strangle(MultiLegStrategy):
        """
        Strangle
        """

    class CalendarCallSpread(MultiLegStrategy):
        """
        Calendar call spread
        """

    class CalendarPutSpread(MultiLegStrategy):
        """
        Calendar put spread
        """

class MultiLegPosition:
    """
    Multi-leg position direction
    """

    class Unknown(MultiLegPosition):
        """
        Unknown
        """

    class Long(MultiLegPosition):
        """
        Long
        """

    class Short(MultiLegPosition):
        """
        Short
        """

class ContractDirection:
    """
    Option contract type
    """

    class Unknown(ContractDirection):
        """
        Unknown
        """

    class Call(ContractDirection):
        """
        Call
        """

    class Put(ContractDirection):
        """
        Put
        """

class MultiLegOrderLeg:
    """
    A leg of a multi-leg combination order
    """

    symbol: str
    """
    Option symbol, in `ticker.region` format
    """

    side: Type[OrderSide]
    """
    Order side
    """

    position: Type[MultiLegPosition]
    """
    Position direction
    """

    ratio_quantity: Decimal
    """
    Leg ratio quantity
    """

    strike_price: Optional[Decimal]
    """
    Strike price
    """

    expire_date: Optional[date]
    """
    Option expiry date
    """

    contract_direction: Type[ContractDirection]
    """
    Contract type
    """

class MultiLegInfo:
    """
    Multi-leg strategy information
    """

    strategy: Type[MultiLegStrategy]
    """
    Multi-leg strategy
    """

    strategy_name: str
    """
    Strategy name
    """

    multileg_id: str
    """
    Multi-leg combination ID
    """

    code: str
    """
    Multi-leg combination code
    """

    legs: List[MultiLegOrderLeg]
    """
    Legs of the combination order
    """

class Order:
    """
    Order
    """

    order_id: str
    """
    Order ID
    """

    status: Type[OrderStatus]
    """
    Order status
    """

    stock_name: str
    """
    Stock name
    """

    quantity: Decimal
    """
    Submitted quantity
    """

    executed_quantity: Decimal
    """
    Executed quantity
    """

    price: Optional[Decimal]
    """
    Submitted price
    """

    executed_price: Optional[Decimal]
    """
    Executed price
    """

    submitted_at: datetime
    """
    Submitted time
    """

    side: Type[OrderSide]
    """
    Order side
    """

    symbol: str
    """
    Security code
    """

    order_type: Type[OrderType]
    """
    Order type
    """

    last_done: Optional[Decimal]
    """
    Last done
    """

    trigger_price: Optional[Decimal]
    """
    `LIT` / `MIT` Order Trigger Price
    """

    msg: str
    """
    Rejected Message or remark
    """

    tag: Type[OrderTag]
    """
    Order tag
    """

    time_in_force: Type[TimeInForceType]
    """
    Time in force type
    """

    expire_date: Optional[date]
    """
    Long term order expire date
    """

    updated_at: Optional[datetime]
    """
    Last updated time
    """

    trigger_at: Optional[datetime]
    """
    Conditional order trigger time
    """

    trailing_amount: Optional[Decimal]
    """
    `TSMAMT` / `TSLPAMT` order trailing amount
    """

    trailing_percent: Optional[Decimal]
    """
    `TSMPCT` / `TSLPPCT` order trailing percent
    """

    limit_offset: Optional[Decimal]
    """
    `TSLPAMT` / `TSLPPCT` order limit offset amount
    """

    trigger_status: Optional[Type[TriggerStatus]]
    """
    Conditional order trigger status
    """

    currency: str
    """
    Currency
    """

    outside_rth: Optional[Type[OutsideRTH]]
    """
    Enable or disable outside regular trading hours
    """

    limit_depth_level: Optional[int]
    """
    Limit depth level
    """

    trigger_count: Optional[int]
    """
    Trigger count
    """

    monitor_price: Optional[Decimal]
    """
    Monitor price
    """

    remark: str
    """
    Remark
    """

    delayed_until: Optional[datetime]
    """
    Time-condition submit time (``None`` when the order is not a time-condition order)
    """

    attached_orders: List[AttachedOrderDetail]
    """
    Attached orders
    """

    multi_leg: Optional[MultiLegInfo]
    """
    Multi-leg strategy information (only present for multi-leg option
    combination orders)
    """

class CommissionFreeStatus:
    """
    Commission-free Status
    """

    class Unknown(CommissionFreeStatus):
        """
        Unknown
        """

    class None_(CommissionFreeStatus):
        """
        None
        """

    class Calculated(CommissionFreeStatus):
        """
        Commission-free amount to be calculated
        """

    class Pending(CommissionFreeStatus):
        """
        Pending commission-free
        """

    class Ready(CommissionFreeStatus):
        """
        Commission-free applied
        """

class DeductionStatus:
    """
    Deduction status
    """

    class Unknown(DeductionStatus):
        """
        Unknown
        """

    class None_(DeductionStatus):
        """
        None
        """

    class NoData(DeductionStatus):
        """
        Settled with no data
        """

    class Pending(DeductionStatus):
        """
        Settled and pending distribution
        """

    class Done(DeductionStatus):
        """
        Settled and distributed
        """

class ChargeCategoryCode:
    """
    Charge category code
    """

    class Unknown(ChargeCategoryCode):
        """
        Unknown
        """

    class Broker(ChargeCategoryCode):
        """
        Broker
        """

    class Third(ChargeCategoryCode):
        """
        Third
        """

class OrderHistoryDetail:
    """
    Order history detail
    """

    price: Decimal
    """
    Executed price for executed orders, submitted price for expired, canceled, rejected orders, etc.
    """

    quantity: Decimal
    """
    Executed quantity for executed orders, remaining quantity for expired, canceled, rejected orders, etc.
    """

    status: Type[OrderStatus]
    """
    Order status
    """

    msg: str
    """
    Execution or error message
    """

    time: datetime
    """
    Occurrence time
    """

class OrderChargeFee:
    """
    Order charge fee
    """

    code: str
    """
    Charge code
    """

    name: str
    """
    Charge name
    """

    amount: Decimal
    """
    Charge amount
    """

    currency: str
    """
    Charge currency
    """

class OrderChargeItem:
    """
    Order charge item
    """

    code: Type[ChargeCategoryCode]
    """
    Charge category code
    """

    name: str
    """
    Charge category name
    """

    fees: List[OrderChargeFee]
    """
    Charge details
    """

class OrderChargeDetail:
    """
    Order charge detail
    """

    total_amount: Decimal
    """
    Total charges amount
    """

    currency: str
    """
    Settlement currency
    """

    items: List[OrderChargeItem]
    """
    Order charge items
    """

class OrderDetail:
    """
    Order detail
    """

    order_id: str
    """
    Order ID
    """

    status: Type[OrderStatus]
    """
    Order status
    """

    stock_name: str
    """
    Stock name
    """

    quantity: Decimal
    """
    Submitted quantity
    """

    executed_quantity: Decimal
    """
    Executed quantity
    """

    price: Optional[Decimal]
    """
    Submitted price
    """

    executed_price: Optional[Decimal]
    """
    Executed price
    """

    submitted_at: datetime
    """
    Submitted time
    """

    side: Type[OrderSide]
    """
    Order side
    """

    symbol: str
    """
    Security code
    """

    order_type: Type[OrderType]
    """
    Order type
    """

    last_done: Optional[Decimal]
    """
    Last done
    """

    trigger_price: Optional[Decimal]
    """
    `LIT` / `MIT` Order Trigger Price
    """

    msg: str
    """
    Rejected Message or remark
    """

    tag: Type[OrderTag]
    """
    Order tag
    """

    time_in_force: Type[TimeInForceType]
    """
    Time in force type
    """

    expire_date: Optional[date]
    """
    Long term order expire date
    """

    updated_at: Optional[datetime]
    """
    Last updated time
    """

    trigger_at: Optional[datetime]
    """
    Conditional order trigger time
    """

    trailing_amount: Optional[Decimal]
    """
    `TSMAMT` / `TSLPAMT` order trailing amount
    """

    trailing_percent: Optional[Decimal]
    """
    `TSMPCT` / `TSLPPCT` order trailing percent
    """

    limit_offset: Optional[Decimal]
    """
    `TSLPAMT` / `TSLPPCT` order limit offset amount
    """

    trigger_status: Optional[Type[TriggerStatus]]
    """
    Conditional order trigger status
    """

    currency: str
    """
    Currency
    """

    outside_rth: Optional[Type[OutsideRTH]]
    """
    Enable or disable outside regular trading hours
    """

    limit_depth_level: Optional[int]
    """
    Limit depth level
    """

    trigger_count: Optional[int]
    """
    Trigger count
    """

    monitor_price: Optional[Decimal]
    """
    Monitor price
    """

    remark: str
    """
    Remark
    """

    delayed_until: Optional[datetime]
    """
    Time-condition submit time (``None`` when the order is not a time-condition order)
    """

    free_status: Type[CommissionFreeStatus]
    """
    Commission-free Status
    """

    free_amount: Optional[Decimal]
    """
    Commission-free amount
    """

    free_currency: Optional[str]
    """
    Commission-free currency
    """

    deductions_status: Type[DeductionStatus]
    """
    Deduction status
    """

    deductions_amount: Optional[Decimal]
    """
    Deduction amount
    """

    deductions_currency: Optional[str]
    """
    Deduction currency
    """

    platform_deducted_status: Type[DeductionStatus]
    """
    Platform fee deduction status
    """

    platform_deducted_amount: Optional[Decimal]
    """
    Platform deduction amount
    """

    platform_deducted_currency: Optional[str]
    """
    Platform deduction currency
    """

    history: List[OrderHistoryDetail]
    """
    Order history details
    """

    charge_detail: Optional[OrderChargeDetail]
    """
    Order charges
    """

    attached_orders: List[AttachedOrderDetail]
    """
    Attached orders
    """

    multi_leg: Optional[MultiLegInfo]
    """
    Multi-leg strategy information (only present for multi-leg option
    combination orders)
    """

class SubmitOrderResponse:
    """
    Response for submit order request
    """

    order_id: str
    """
    Order id
    """

class CashInfo:
    """
    CashInfo
    """

    withdraw_cash: Decimal
    """
    Withdraw cash
    """
    available_cash: Decimal
    """
    Available cash
    """
    frozen_cash: Decimal
    """
    Frozen cash
    """
    settling_cash: Decimal
    """
    Cash to be settled
    """
    currency: str
    """
    Currency
    """
    redemption_cash: Decimal
    """
    Redeemable cash
    """

class FrozenTransactionFee:
    currency: str
    """
    Currency
    """

    frozen_transaction_fee: Decimal
    """
    Frozen transaction fee
    """

class AccountBalance:
    """
    Account balance
    """

    total_cash: Decimal
    """
    Total cash
    """
    max_finance_amount: Decimal
    """
    Maximum financing amount
    """
    remaining_finance_amount: Decimal
    """
    Remaining financing amount
    """
    risk_level: int
    """
    Risk control level
    """
    margin_call: Decimal
    """
    Margin call
    """
    currency: str
    """
    Currency
    """
    cash_infos: List[CashInfo]
    """
    Cash details
    """

    net_assets: Decimal
    """
    Net assets
    """

    init_margin: Decimal
    """
    Initial margin
    """

    maintenance_margin: Decimal
    """
    Maintenance margin
    """

    buy_power: Decimal
    """
    Buy power
    """

    frozen_transaction_fees: List[FrozenTransactionFee]
    """
    Frozen transaction fees
    """

class BalanceType:
    class Unknown(BalanceType): ...
    class Cash(BalanceType): ...
    class Stock(BalanceType): ...
    class Fund(BalanceType): ...

class CashFlowDirection:
    """
    Cash flow direction
    """

    class Unknown(CashFlowDirection):
        """
        Unknown
        """

        ...

    class Out(CashFlowDirection):
        """
        Out
        """

        ...

    class In(CashFlowDirection):
        """
        In
        """

        ...

class CashFlow:
    """
    Cash flow
    """

    transaction_flow_name: str
    """
    Cash flow name
    """

    direction: Type[CashFlowDirection]
    """
    Outflow direction
    """

    business_type: Type[BalanceType]
    """
    Balance type
    """

    balance: Decimal
    """
    Cash amount
    """

    currency: str
    """
    Cash currency
    """

    business_time: datetime
    """
    Business time
    """

    symbol: Optional[str]
    """
    Associated Stock code information
    """

    description: str
    """
    Cash flow description
    """

class FundPosition:
    """
    Fund position
    """

    counter_id: str
    """
    Fund counter id (the ISIN is the last ``/``-separated segment)
    """

    current_net_asset_value: Decimal
    """
    Current equity
    """

    net_asset_value_day: datetime
    """
    Current equity PyDecimal
    """

    symbol_name: str
    """
    Fund name
    """

    currency: str
    """
    Currency
    """

    cost_net_asset_value: Decimal
    """
    Net cost
    """

    holding_units: Decimal
    """
    Holding units
    """

class FundPositionChannel:
    """
    Fund position channel
    """

    account_channel: str
    """
    Account type
    """

    positions: List[FundPosition]
    """
    Fund positions
    """

class FundPositionsResponse:
    """
    Fund positions response
    """

    channels: List[FundPositionChannel]
    """
    Channels
    """

class StockPosition:
    """
    Stock position
    """

    symbol: str
    """
    Stock code
    """

    symbol_name: str
    """
    Stock name
    """

    quantity: Decimal
    """
    The number of holdings
    """

    available_quantity: Decimal
    """
    Available quantity
    """

    currency: str
    """
    Currency
    """

    cost_price: Decimal
    """
    Cost Price(According to the client's choice of average purchase or diluted cost)
    """

    market: Market
    """
    Market
    """

    init_quantity: Optional[Decimal]
    """
    Initial position before market opening
    """

class StockPositionChannel:
    """
    Stock position channel
    """

    account_channel: str
    """
    Account type
    """

    positions: List[StockPosition]
    """
    Stock positions
    """

class StockPositionsResponse:
    """
    Stock positions response
    """

    channels: List[StockPositionChannel]
    """
    Channels
    """

class TopicType:
    """
    Topic type
    """

    class Private(TopicType):
        """
        Private notification for trade
        """

        ...

class MarginRatio:
    """
    Margin ratio
    """

    im_factor: Decimal
    """
    Initial margin ratio
    """

    mm_factor: Decimal
    """
    Maintain the initial margin ratio
    """

    fm_factor: Decimal
    """
    Forced close-out margin ratio
    """

class RiskAssessment:
    """
    Risk assessment (suitability questionnaire) result of the current member
    """

    risk: str
    """
    Risk level of the latest questionnaire (e.g. ``A5``). The server does not document the scale, so do not infer an ordering between levels.
    """

    pi: int
    """
    Professional investor (PI) status code. The server does not document the code values; treat it as opaque.
    """

    approvals: dict[str, str]
    """
    Approval states keyed by item (e.g. ``car``, ``cka``, ``risk_audit``). Values are strings, not booleans: ``is_corporate_client`` arrives as ``"true"`` / ``"false"``.
    """

    re_authentication: str
    """
    Re-authentication flag, as returned by the server (empty when not set)
    """

    pi_end_at: int
    """
    Professional investor status end time, as returned by the server (``0`` when not set). Raw integer: the unit (seconds or milliseconds) is not documented, so it is not converted to a timestamp.
    """

    deadlines: dict[str, int]
    """
    Deadlines keyed by item, as returned by the server. Raw integers with the same undocumented unit as ``pi_end_at``.
    """

    risk_assessment_at: str
    """
    Date of the latest risk assessment, as returned by the server (e.g. ``2026-10-14``). Kept as the server's string: the ``yyyy-mm-dd`` form is not documented to be guaranteed. May be empty; a null or absent value also decodes to an empty string, so emptiness does not by itself mean "never assessed".
    """

    score: int
    """
    Questionnaire score
    """

    strategy_risk_levels: List[str]
    """
    Strategy risk levels of the member. The server does not document what these levels permit, so do not read them as a trading entitlement.
    """

class EstimateMaxPurchaseQuantityResponse:
    """
    Response for estimate maximum purchase quantity
    """

    cash_max_qty: Decimal
    """
    Cash available quantity
    """

    margin_max_qty: Decimal
    """
    Margin available quantity
    """

class EstimateMultiLegAvailableQuantityResponse:
    """
    Response for estimating a multi-leg option combination's tradable quantity
    and margin impact
    """

    max_open_qty: Decimal
    """
    Maximum number of combinations the account can open. The server returns
    `i64::MAX` (9223372036854775807) when the legs do not form the given
    strategy; treat that as no usable estimate
    """

    unit_margin: Decimal
    """
    Funds required per combination unit: the net debit at current market prices
    for debit (premium-paying) combinations, or the margin requirement for
    credit / short combinations
    """

    initial_margin_change: Decimal
    """
    Change of the initial margin after placing `submitted_quantity` combinations
    (after minus before); `0` for debit combinations, which consume cash instead
    """

    maintenance_margin_change: Decimal
    """
    Change of the maintenance margin after placing `submitted_quantity`
    combinations (after minus before); `0` for debit combinations, which consume
    cash instead
    """

class TradeContext:
    """
    Trade context

    Args:
        config: Configuration object
    """

    def __init__(self, config: Config) -> None: ...
    def set_on_order_changed(
        self, callback: Callable[[PushOrderChanged], None]
    ) -> None:
        """
        Set order changed callback, after receiving the order changed event, it will call back to this function.
        """

    def subscribe(self, topics: List[Type[TopicType]]) -> None:
        """
        Subscribe

        Args:
            topics: Topic list

        Examples:
            ::

                from time import sleep
                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, TradeContext, Config, OrderSide, OrderType, TimeInForceType, PushOrderChanged, TopicType


                def on_order_changed(event: PushOrderChanged):
                    print(event)


                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)
                ctx.set_on_order_changed(on_order_changed)
                ctx.subscribe([TopicType.Private])

                resp = ctx.submit_order(
                    side = OrderSide.Buy,
                    symbol = "700.HK",
                    order_type = OrderType.LO,
                    submitted_price = Decimal(50),
                    submitted_quantity = Decimal(200),
                    time_in_force = TimeInForceType.Day,
                    remark = "Hello from Python SDK",
                )
                print(resp)
                sleep(5)  # waiting for push event
        """

    def unsubscribe(self, topics: List[Type[TopicType]]) -> None:
        """
        Unsubscribe

        Args:
            topics: Topic list
        """

    def history_executions(
        self,
        symbol: Optional[str] = None,
        start_at: Optional[datetime] = None,
        end_at: Optional[datetime] = None,
    ) -> List[Execution]:
        """
        Get history executions

        ``side`` may be ``OrderSide.Unknown`` on Longbridge US accounts.

        Args:
            symbol: Filter by security code, example: `700.HK`, `AAPL.US`
            start_at: Start time
            end_at: End time

        Returns:
            Execution list

        Examples:
            ::

                from datetime import datetime
                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.history_executions(
                    symbol = "700.HK",
                    start_at = datetime(2022, 5, 9),
                    end_at = datetime(2022, 5, 12),
                )
                print(resp)
        """

    def today_executions(
        self, symbol: Optional[str] = None, order_id: Optional[str] = None
    ) -> List[Execution]:
        """
        Get today executions

        Args:
            symbol: Filter by security code
            order_id: Filter by Order ID

        Returns:
            Execution list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.today_executions(symbol = "700.HK")
                print(resp)
        """

    def all_executions(
        self,
        symbol: Optional[str] = None,
        order_id: Optional[str] = None,
        start_at: Optional[datetime] = None,
        end_at: Optional[datetime] = None,
        page: Optional[int] = None,
    ) -> AllExecutionsResponse:
        """
        Get all executions

        AP accounts only: US data-center accounts get a region error; use ``history_executions`` instead.

        Args:
            symbol: Filter by security code
            order_id: Filter by order ID
            start_at: Start time filter
            end_at: End time filter
            page: Page number

        Returns:
            All executions response
        """

    def history_orders(
        self,
        symbol: Optional[str] = None,
        status: Optional[List[Type[OrderStatus]]] = None,
        side: Optional[Type[OrderSide]] = None,
        market: Optional[Type[Market]] = None,
        start_at: Optional[datetime] = None,
        end_at: Optional[datetime] = None,
    ) -> List[Order]:
        """
        Get history orders

        Args:
            symbol: Filter by security code
            status: Filter by order status
            side: Filter by order side
            market: Filter by market type
            start_at: Start time
            end_at: End time

        Returns:
            Order list

        Examples:
            ::

                from datetime import datetime
                from longbridge.openapi import OAuthBuilder, TradeContext, Config, OrderStatus, OrderSide, Market

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.history_orders(
                    symbol = "700.HK",
                    status = [OrderStatus.Filled, OrderStatus.New],
                    side = OrderSide.Buy,
                    market = Market.HK,
                    start_at = datetime(2022, 5, 9),
                    end_at = datetime(2022, 5, 12),
                )
                print(resp)
        """

    def today_orders(
        self,
        symbol: Optional[str] = None,
        status: Optional[List[Type[OrderStatus]]] = None,
        side: Optional[Type[OrderSide]] = None,
        market: Optional[Type[Market]] = None,
        order_id: Optional[str] = None,
        is_attached: bool = False,
    ) -> List[Order]:
        """
        Get today orders

        Args:
            symbol: Filter by security code
            status: Filter by order status
            side: Filter by order side
            market: Filter by market type
            order_id: Filter by order id
            is_attached: When set together with order_id, indicates that order_id is an attached sub-order ID. The server will look up using the attached order ID instead of treating it as a regular order ID. Has no effect without order_id

        Returns:
            Order list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config, OrderStatus, OrderSide, Market

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.today_orders(
                    symbol = "700.HK",
                    status = [OrderStatus.Filled, OrderStatus.New],
                    side = OrderSide.Buy,
                    market = Market.HK,
                )
                print(resp)
        """

    def replace_order(
        self,
        order_id: str,
        quantity: Decimal,
        price: Optional[Decimal] = None,
        trigger_price: Optional[Decimal] = None,
        limit_offset: Optional[Decimal] = None,
        trailing_amount: Optional[Decimal] = None,
        trailing_percent: Optional[Decimal] = None,
        limit_depth_level: Optional[int] = None,
        trigger_count: Optional[int] = None,
        monitor_price: Optional[Decimal] = None,
        remark: Optional[str] = None,
        attached_params: Optional[ReplaceAttachedParams] = None,
        delayed_until: Optional[datetime] = None,
        clear_delayed_until: bool = False,
    ) -> None:
        """
        Replace order

        Args:
            quantity: Replaced quantity
            price: Replaced price
            trigger_price: Trigger price (`LIT` / `MIT` Order Required)
            limit_offset: Limit offset amount (`TSLPAMT` / `TSLPPCT` Required)
            trailing_amount: Trailing amount (`TSLPAMT` / `TSMAMT` Required)
            trailing_percent: Trailing percent (`TSLPPCT` / `TSMAPCT` Required)
            limit_depth_level: Limit depth level
            trigger_count: Trigger count
            monitor_price: Monitor price
            remark: Remark (Maximum 64 characters)
            delayed_until: New time-condition submit time (later than now, at most 90 days ahead); ``None`` keeps the current time condition. Pass a timezone-aware datetime; a naive one is read as UTC (``Order.delayed_until`` is naive local time, so call ``.astimezone()`` on it before passing it back)
            clear_delayed_until: Clear the time condition, turning the order into a regular order (takes precedence over ``delayed_until``)

        Examples:
            ::

                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                ctx.replace_order(
                    order_id = "709043056541253632",
                    quantity = Decimal(100),
                    price = Decimal(100),
                )
        """

    def submit_order(
        self,
        symbol: str,
        order_type: Type[OrderType],
        side: Type[OrderSide],
        submitted_quantity: Decimal,
        time_in_force: Type[TimeInForceType],
        submitted_price: Optional[Decimal] = None,
        trigger_price: Optional[Decimal] = None,
        limit_offset: Optional[Decimal] = None,
        trailing_amount: Optional[Decimal] = None,
        trailing_percent: Optional[Decimal] = None,
        expire_date: Optional[date] = None,
        outside_rth: Optional[Type[OutsideRTH]] = None,
        limit_depth_level: Optional[int] = None,
        trigger_count: Optional[int] = None,
        monitor_price: Optional[Decimal] = None,
        remark: Optional[str] = None,
        client_request_id: Optional[str] = None,
        attached_params: Optional[SubmitAttachedParams] = None,
        delayed_until: Optional[datetime] = None,
    ) -> SubmitOrderResponse:
        """
        Submit order

        Args:
            symbol: Security code
            order_type: Order type
            side: Order Side
            submitted_quantity: Submitted quantity
            time_in_force: Time in force type
            submitted_price: Submitted price
            trigger_price: Trigger price (`LIT` / `MIT` Required)
            limit_offset: Limit offset amount (`TSLPAMT` / `TSLPPCT` Required)
            trailing_amount: Trailing amount (`TSLPAMT` / `TSMAMT` Required)
            trailing_percent: Trailing percent (`TSLPPCT` / `TSMAPCT` Required)
            expire_date: Long term order expire date (Required when `time_in_force` is `GoodTilDate`)
            outside_rth: Enable or disable outside regular trading hours
            limit_depth_level: Limit depth level
            trigger_count: Trigger count
            monitor_price: Monitor price
            remark: Remark (Maximum 64 characters)
            client_request_id: Idempotent request ID. If not specified, idempotency control is skipped. The server caches this ID for 10 minutes to prevent duplicate orders.
            attached_params: Attached order parameters
            delayed_until: Time-condition submit time. The order is held in ``DelayedNotReported`` status and only submitted at this time (later than now, at most 90 days ahead). Pass a timezone-aware datetime; a naive one is read as UTC (``Order.delayed_until`` is naive local time, so call ``.astimezone()`` on it before passing it back)

        Returns:
            Response

        Examples:
            ::

                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, TradeContext, Config, OrderSide, OrderType, TimeInForceType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.submit_order(
                    side = OrderSide.Buy,
                    symbol = "700.HK",
                    order_type = OrderType.LO,
                    submitted_price = Decimal(50),
                    submitted_quantity = Decimal(200),
                    time_in_force = TimeInForceType.Day,
                    remark = "Hello from Python SDK",
                )
                print(resp)
        """

    def submit_multileg(
        self,
        side: Type[OrderSide],
        order_type: Type[OrderType],
        submitted_quantity: Decimal,
        strategy: Type[MultiLegStrategy],
        legs: List[Tuple[str, Decimal]],
        submitted_price: Optional[Decimal] = None,
        remark: Optional[str] = None,
        client_request_id: Optional[str] = None,
        delayed_until: Optional[datetime] = None,
    ) -> SubmitOrderResponse:
        """
        Submit a multi-leg option combination order (such as vertical spreads,
        straddles, strangles, collars, etc.). All legs are submitted together
        as a single strategy order.

        Args:
            side: Order Side
            order_type: Order type
            submitted_quantity: Submitted quantity (number of combinations)
            strategy: Multi-leg strategy
            legs: Legs of the combination order, a list of `(symbol, ratio_quantity)` tuples. Each ``ratio_quantity`` must be positive — a leg's direction comes from
                ``strategy`` plus ``side``, not from the sign of the ratio; a negative or
                zero ratio is rejected by the server with ``602001``
            submitted_price: Submitted price (required for limit order types such as `LO`)
            remark: Remark (Maximum 255 characters)
            client_request_id: Idempotent request ID. If not specified, idempotency control is skipped. The server caches this ID for 10 minutes to prevent duplicate orders.
            delayed_until: Time-condition submit time (later than now, at most 90 days ahead; only ``LO`` / ``MO`` support time conditions). Pass a timezone-aware datetime; a naive one is read as UTC (``Order.delayed_until`` is naive local time, so call ``.astimezone()`` on it before passing it back)

        Returns:
            Response

        Examples:
            ::

                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, TradeContext, Config, OrderSide, OrderType, MultiLegStrategy

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.submit_multileg(
                    side = OrderSide.Buy,
                    order_type = OrderType.LO,
                    submitted_quantity = Decimal(1),
                    strategy = MultiLegStrategy.VerticalCallSpread,
                    submitted_price = Decimal("1.5"),
                    legs = [
                        ("QQQ260731C764000.US", Decimal(1)),
                        ("QQQ260731C767000.US", Decimal(1)),
                    ],
                )
                print(resp)
        """

    def cancel_order(self, order_id: str, is_attached: bool = False) -> None:
        """
        Cancel order

        Args:
            order_id: Order ID
            is_attached: When set together with order_id, indicates that order_id is an attached sub-order ID. The server will look up using the attached order ID instead of treating it as a regular order ID. Has no effect without order_id

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                ctx.cancel_order("709043056541253632")
        """

    def account_balance(self, currency: Optional[str] = None) -> List[AccountBalance]:
        """
        Get account balance

        AP accounts only: US data-center accounts get a region error; use ``us_cash_and_buy_power`` (or ``us_asset_overview``) instead.

        Args:
            currency: Currency

        Returns:
            Account list

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.account_balance()
                print(resp)
        """

    def cash_flow(
        self,
        start_at: datetime,
        end_at: datetime,
        business_type: Optional[Type[BalanceType]] = None,
        symbol: Optional[str] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[CashFlow]:
        """
        Get cash flow

        AP accounts only: US data-center accounts get a region error; use ``us_transaction_history`` instead.

        Args:
            start_at: Start time
            end_at: End time
            business_type: Balance type
            symbol: Target security code
            page: Start page (Default: 1)
            size: Page size (Default: 50)

        Returns:
            Cash flow list

        Examples:
            ::

                from datetime import datetime
                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.cash_flow(
                    start_at = datetime(2022, 5, 9),
                    end_at = datetime(2022, 5, 12),
                )
                print(resp)
        """

    def fund_positions(
        self, symbols: Optional[List[str]] = None
    ) -> FundPositionsResponse:
        """
        Get fund positions

        AP accounts only: US data-center accounts have no fund holdings and get a region error. No US equivalent.

        Args:
            symbols: Filter by fund codes

        Returns:
            Fund positions

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.fund_positions()
                print(resp)
        """

    def stock_positions(
        self, symbols: Optional[List[str]] = None
    ) -> StockPositionsResponse:
        """
        Get stock positions

        AP accounts only: US data-center accounts get a region error; use ``us_asset_overview`` (``stock_list``) instead.

        Args:
            symbols: Filter by stock codes

        Returns:
            Stock positions

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.stock_positions()
                print(resp)
        """

    def margin_ratio(self, symbol: str) -> MarginRatio:
        """
        Get margin ratio

        AP accounts only: US data-center accounts get a region error. No US equivalent; for US margin info see ``us_cash_and_buy_power`` (``margin_status``).

        Args:
            symbol: Security symbol

        Returns:
            Margin ratio

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.margin_ratio("700.HK")
                print(resp)
        """

    def risk_assessment(self) -> RiskAssessment:
        """
        Get the risk assessment (suitability questionnaire) result of the current member

        Returns:
            Risk assessment

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.risk_assessment()
                print(resp)
        """

    def order_detail(self, order_id: str, is_attached: bool = False) -> OrderDetail:
        """
        Get order detail

        AP accounts only: US data-center accounts get a region error; use ``us_order_detail`` instead.

        Args:
            order_id: Order id
            is_attached: When set together with order_id, indicates that order_id is an attached sub-order ID. The server will look up using the attached order ID instead of treating it as a regular order ID. Has no effect without order_id

        Returns:
            Order detail

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.order_detail("701276261045858304")
                print(resp)
        """

    def estimate_max_purchase_quantity(
        self,
        symbol: str,
        order_type: Type[OrderType],
        side: Type[OrderSide],
        price: Optional[Decimal] = None,
        currency: Optional[str] = None,
        order_id: Optional[str] = None,
        fractional_shares: bool = False,
    ) -> EstimateMaxPurchaseQuantityResponse:
        """
        Estimating the maximum purchase quantity for Hong Kong and US stocks, warrants, and options

        Args:
            symbol: Security symbol
            order_type: Order type
            side: Order side
            price: Estimated order price,
            currency: Settlement currency
            order_id: Order ID, required when estimating the maximum purchase quantity for a modified order
            fractional_shares: Get the maximum fractional share buying power

        Returns:
            Response

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, TradeContext, Config, OrderType, OrderSide

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = TradeContext(config)

                resp = ctx.estimate_max_purchase_quantity(
                    symbol = "700.HK",
                    order_type = OrderType.LO,
                    side = OrderSide.Buy,
                )
                print(resp)
        """

    def estimate_multileg_available_quantity(
        self,
        side: Type[OrderSide],
        order_type: Type[OrderType],
        submitted_quantity: Decimal,
        strategy: Type[MultiLegStrategy],
        legs: list[str],
        submitted_price: Optional[Decimal] = None,
    ) -> EstimateMultiLegAvailableQuantityResponse:
        """
        Estimate a multi-leg option combination's maximum tradable quantity and
        margin impact before submitting the order (US market only).

        Args:
            side: Order side of the combination
            order_type: Order type, ``LO`` or ``MO`` only (other order types are rejected)
            submitted_quantity: Submitted quantity (number of combinations)
            strategy: Multi-leg strategy
            legs: Combination leg symbols (``ticker.region`` format)
            submitted_price: Estimated order price, required for ``LO``; the estimate is currently computed from market prices, so it does not change the result

        Returns:
            Response
        """

    def us_query_orders(
        self,
        symbol: Optional[str] = None,
        action: int = 0,
        start_at: int = 0,
        end_at: int = 0,
        query_type: int = 0,
        page: int = 1,
        limit: int = 20,
    ) -> str:
        """Query US order list (paginated). Returns JSON string. US token required.

        Args:
            symbol: Optional symbol filter, e.g. ``"AAPL.US"``
            action: Direction filter: 0=all, 1=buy, 2=sell
            start_at: Start timestamp (unix seconds); 0 = last 90 days
            end_at: End timestamp (unix seconds); 0 = now
            query_type: 0=all (incl. Rejected), 1=pending, 2=history (filled only)
            page: Page number, 1-based
            limit: Page size

        Returns:
            JSON string with order list
        """
        ...

    def us_order_detail(self, order_id: str) -> "USOrderDetailResponse":
        """Get US order detail. US token required.

        Args:
            order_id: Order ID

        Returns:
            :class:`USOrderDetailResponse`
        """
        ...

    def us_asset_overview(self) -> "USAssetOverview":
        """Get US account asset overview. US token required.

        Returns:
            :class:`USAssetOverview` with stock, option, and crypto positions
            plus purchasing power
        """
        ...

    def us_realized_pl(self, currency: str, category: Optional[str] = None) -> "USRealizedPL":
        """Get realized P&L for the US account. US token required.

        Args:
            currency: Currency (e.g. ``"USD"``)
            category: Asset category filter: ``"ALL"``, ``"STOCK"``,
                ``"OPTION"``, or ``"CRYPTO"``; ``None`` for all

        Returns:
            :class:`USRealizedPL`
        """
        ...

    def us_cash_and_buy_power(self, currency: Optional[str] = None) -> "USCashAndBuyPower":
        """Get cash, buying power and margin status for the US account. US token required.

        Args:
            currency: Currency (e.g. ``"USD"``); ``None`` for the server default

        Returns:
            :class:`USCashAndBuyPower`
        """
        ...

    def us_available_holding(
        self,
        symbol: str,
        equity_type: Optional[str] = None,
        position_side: Optional[str] = None,
    ) -> "USAvailableHolding":
        """Get the quantity of a US holding that is available to trade. US token required.

        Args:
            symbol: Security symbol, e.g. ``"AAPL.US"``, an option symbol such as
                ``"AAPL261120C345000.US"``, or a crypto pair such as ``"BTCUSD.BKKT"``
            equity_type: ``"STOCK"`` (default), ``"OPTION"`` or ``"CRYPTO"``
            position_side: ``"LONG"`` (default) or ``"SHORT"``

        Returns:
            :class:`USAvailableHolding`
        """
        ...

    def us_transaction_history(
        self,
        start_at: datetime,
        end_at: datetime,
        page: int = 1,
        size: int = 20,
        types: Optional[List[str]] = None,
        currency: Optional[str] = None,
    ) -> "USTransactionHistory":
        """Get the US account transaction history, one page at a time. US token required.

        Args:
            start_at: Start time (inclusive)
            end_at: End time (inclusive)
            page: Page number, starting at 1
            size: Page size
            types: Transaction types to include; ``None`` for all. Values:
                ``"TT_DEPOSIT_AND_WITHDRAWAL"``, ``"TT_STOCKS_AND_ETFS_TRADING"``,
                ``"TT_OPTIONS_TRADING"``, ``"TT_CRYPTO_TRADING"``,
                ``"TT_CORPORATE_ACTION"``, ``"TT_TRANSFER_IN_AND_OUT"``,
                ``"TT_CRYPTO_TRANSFER"``, ``"TT_MARGIN_FINANCING"``, ``"TT_OTHER"``
            currency: Currency filter (e.g. ``"USD"``); ``None`` for all

        Returns:
            :class:`USTransactionHistory`
        """
        ...

    def us_exchange_rates(self) -> "USExchangeRates":
        """Get the exchange rates used by the US account. US token required.

        Returns:
            :class:`USExchangeRates`
        """
        ...

    def set_on_grid_order_changed(self, callback: Callable[["PushGridOrderChanged"], None]) -> None:
        """Set the grid-order-changed push callback."""
        ...

class TriggerPriceType:
    """
    How grid trigger thresholds are interpreted
    """

    class Unknown(TriggerPriceType):
        """
        Unknown / unset
        """

    class Spread(TriggerPriceType):
        """
        Trigger by absolute price spread
        """

    class Percent(TriggerPriceType):
        """
        Trigger by percent
        """

class GridTimeInForce:
    """
    Time in force for a grid order
    """

    class Day(GridTimeInForce):
        """
        Day order
        """

    class GoodTilCanceled(GridTimeInForce):
        """
        Good-til-canceled
        """

    class GoodTilDate(GridTimeInForce):
        """
        Good-til-date
        """

    class Unknown(GridTimeInForce):
        """
        Unknown value
        """

class GridLimitEvent:
    """
    Action taken when a grid boundary is reached
    """

    class Unknown(GridLimitEvent):
        """
        Unknown / unset
        """

    class Ignore(GridLimitEvent):
        """
        Ignore - keep the grid running
        """

    class CloseAtLast(GridLimitEvent):
        """
        Close the position at the last price
        """

class GridTradeRule:
    """
    Grid trading rule - parameters for submit / replace.

    The constructor takes the minimum field set a valid grid order requires as
    positional arguments; the remaining fields are optional keyword arguments.
    The trigger thresholds are expressed as a ``trigger_price_type``
    (``TriggerPriceType.Spread`` or ``TriggerPriceType.Percent``) plus the
    up / down values that go with it.

    Args:
        base_price: Base price
        upper_price: Upper price bound
        lower_price: Lower price bound
        trigger_price_type: Trigger price type (``Spread`` or ``Percent``)
        trigger_up: Upward trigger threshold (spread or percent)
        trigger_down: Downward trigger threshold (spread or percent)
        quantity: Quantity per trigger
        upper_quantity: Quantity handled at the upper bound
        lower_quantity: Quantity handled at the lower bound
        time_in_force: Time in force
        upper_limit_event: Action at the upper bound
        lower_limit_event: Action at the lower bound
        trigger_sell_depth: Sell-side order-book depth
        trigger_buy_depth: Buy-side order-book depth
        grid_order_type_up: Sell-side grid order type (`GMO` / `GLO` / `GTG`)
        grid_order_type_down: Buy-side grid order type (`GMO` / `GLO` / `GTG`)
        multiple_trigger: Whether a single grid level may trigger multiple times
        support_shortsell: Whether short selling is allowed
        rth: Regular trading hours flag
        expire_time: Expiry time (unix timestamp, GTD)
    """

    def __init__(
        self,
        base_price: Decimal,
        upper_price: Decimal,
        lower_price: Decimal,
        trigger_price_type: Type[TriggerPriceType],
        trigger_up: Decimal,
        trigger_down: Decimal,
        quantity: Decimal,
        upper_quantity: Decimal,
        lower_quantity: Decimal,
        time_in_force: Type[GridTimeInForce],
        *,
        upper_limit_event: Optional[Type[GridLimitEvent]] = None,
        lower_limit_event: Optional[Type[GridLimitEvent]] = None,
        trigger_sell_depth: Optional[int] = None,
        trigger_buy_depth: Optional[int] = None,
        grid_order_type_up: Optional[str] = None,
        grid_order_type_down: Optional[str] = None,
        multiple_trigger: Optional[bool] = None,
        support_shortsell: Optional[bool] = None,
        rth: Optional[int] = None,
        expire_time: Optional[int] = None,
    ) -> None: ...

class SubmitGridOrderResponse:
    """
    Response for submit grid trading order request
    """

    order_id: str
    """
    Grid master order id
    """

class GridOrder:
    """
    A grid trading order (element of the list / by-ids responses)
    """

    order_id: str
    """
    Grid master order ID
    """
    symbol: str
    """
    Security symbol (e.g. `700.HK`)
    """
    stock_name: str
    """
    Stock name
    """
    market: str
    """
    Market
    """
    status: str
    """
    Order status
    """
    grid_status: str
    """
    Grid running status
    """
    submitted_base_price: Optional[Decimal]
    """
    Submitted base price
    """
    current_base_price: Optional[Decimal]
    """
    Current base price
    """
    pre_trigger_base_price: Optional[Decimal]
    """
    Base price before the last trigger
    """
    post_trigger_base_price: Optional[Decimal]
    """
    Base price after the last trigger
    """
    upper_limit_price: Optional[Decimal]
    """
    Upper price bound
    """
    lower_limit_price: Optional[Decimal]
    """
    Lower price bound
    """
    trigger_price_type: Type[TriggerPriceType]
    """
    Trigger price type
    """
    trigger_spread_up: Optional[Decimal]
    """
    Upward trigger spread
    """
    trigger_spread_down: Optional[Decimal]
    """
    Downward trigger spread
    """
    trigger_percent_up: Optional[Decimal]
    """
    Upward trigger percent
    """
    trigger_percent_down: Optional[Decimal]
    """
    Downward trigger percent
    """
    pullback_percent: Optional[Decimal]
    """
    Pullback percent
    """
    pullback_spread: Optional[Decimal]
    """
    Pullback spread
    """
    rebound_percent: Optional[Decimal]
    """
    Rebound percent
    """
    rebound_spread: Optional[Decimal]
    """
    Rebound spread
    """
    trigger_sell_order_type: str
    """
    Sell-side execution order type (e.g. `MO`)
    """
    trigger_buy_order_type: str
    """
    Buy-side execution order type (e.g. `MO`)
    """
    trigger_sell_depth: int
    """
    Sell-side order-book depth
    """
    trigger_buy_depth: int
    """
    Buy-side order-book depth
    """
    trigger_quantity: Optional[Decimal]
    """
    Quantity per trigger
    """
    trigger_sell_quantity: Optional[Decimal]
    """
    Quantity per sell trigger
    """
    trigger_buy_quantity: Optional[Decimal]
    """
    Quantity per buy trigger
    """
    upper_limit_quantity: Optional[Decimal]
    """
    Quantity handled at the upper bound
    """
    lower_limit_quantity: Optional[Decimal]
    """
    Quantity handled at the lower bound
    """
    upper_limit_event: Type[GridLimitEvent]
    """
    Action at the upper bound
    """
    lower_limit_event: Type[GridLimitEvent]
    """
    Action at the lower bound
    """
    multiple_trigger: bool
    """
    Whether a single grid level may trigger multiple times
    """
    trigger_times: int
    """
    Number of times the grid has triggered
    """
    total_buy_quantity: Optional[Decimal]
    """
    Accumulated bought quantity
    """
    total_sell_quantity: Optional[Decimal]
    """
    Accumulated sold quantity
    """
    total_profit_balance: Optional[Decimal]
    """
    Accumulated profit balance
    """
    settlement_currency: str
    """
    Settlement currency
    """
    time_in_force: Type[GridTimeInForce]
    """
    Time in force
    """
    gtd: str
    """
    Expiry date (`YYYY-MM-DD`, GTD)
    """
    created_at: Optional[datetime]
    """
    Created time
    """
    rth: int
    """
    Regular trading hours flag
    """
    support_shortsell: bool
    """
    Whether short selling is allowed
    """
    grid_order_type_up: str
    """
    Sell-side grid order type (`GMO` / `GLO` / `GTG`)
    """
    grid_order_type_down: str
    """
    Buy-side grid order type (`GMO` / `GLO` / `GTG`)
    """

class GridOrderSubOrder:
    """
    A triggered sub-order carried in the grid order detail
    """

    id: str
    """
    Sub-order ID
    """
    price: Optional[Decimal]
    """
    Order price
    """
    order_type: str
    """
    Order type
    """
    quantity: Optional[Decimal]
    """
    Order quantity
    """
    executed_qty: Optional[Decimal]
    """
    Executed quantity
    """
    action: int
    """
    Buy / sell direction
    """
    status: str
    """
    Order status
    """
    submitted_at: Optional[datetime]
    """
    Submitted time
    """
    rth: int
    """
    Regular trading hours flag
    """

class GridOrderHistory:
    """
    A grid order lifecycle-history entry carried in the grid order detail
    """

    history_id: str
    """
    History entry ID (paging cursor)
    """
    created_at: Optional[datetime]
    """
    Created time
    """
    status: str
    """
    Status at this point
    """
    suspend_reason: str
    """
    Suspend reason, if any
    """
    reason: str
    """
    Additional reason detail, if any
    """

class GridOrderDetail:
    """
    Detail of a grid trading order
    """

    order_id: str
    """
    Grid master order ID
    """
    symbol: str
    """
    Security symbol (e.g. `700.HK`)
    """
    stock_name: str
    """
    Stock name
    """
    status: str
    """
    Order status
    """
    grid_status: str
    """
    Grid running status
    """
    suspend_reason: str
    """
    Suspend reason, if any
    """
    sleeping_reason: str
    """
    Sleeping reason, if any
    """
    submitted_base_price: Optional[Decimal]
    """
    Submitted base price
    """
    current_base_price: Optional[Decimal]
    """
    Current base price
    """
    upper_limit_price: Optional[Decimal]
    """
    Upper price bound
    """
    lower_limit_price: Optional[Decimal]
    """
    Lower price bound
    """
    trigger_price_type: Type[TriggerPriceType]
    """
    Trigger price type
    """
    trigger_spread_up: Optional[Decimal]
    """
    Upward trigger spread
    """
    trigger_spread_down: Optional[Decimal]
    """
    Downward trigger spread
    """
    trigger_percent_up: Optional[Decimal]
    """
    Upward trigger percent
    """
    trigger_percent_down: Optional[Decimal]
    """
    Downward trigger percent
    """
    pullback_percent: Optional[Decimal]
    """
    Pullback percent
    """
    pullback_spread: Optional[Decimal]
    """
    Pullback spread
    """
    rebound_percent: Optional[Decimal]
    """
    Rebound percent
    """
    rebound_spread: Optional[Decimal]
    """
    Rebound spread
    """
    multiple_trigger: bool
    """
    Whether a single grid level may trigger multiple times
    """
    time_in_force: Type[GridTimeInForce]
    """
    Time in force
    """
    trigger_quantity: Optional[Decimal]
    """
    Quantity per trigger
    """
    trigger_sell_quantity: Optional[Decimal]
    """
    Quantity per sell trigger
    """
    trigger_buy_quantity: Optional[Decimal]
    """
    Quantity per buy trigger
    """
    upper_limit_quantity: Optional[Decimal]
    """
    Quantity handled at the upper bound
    """
    lower_limit_quantity: Optional[Decimal]
    """
    Quantity handled at the lower bound
    """
    upper_limit_event: Type[GridLimitEvent]
    """
    Action at the upper bound
    """
    lower_limit_event: Type[GridLimitEvent]
    """
    Action at the lower bound
    """
    trigger_sell_depth: int
    """
    Sell-side order-book depth
    """
    trigger_buy_depth: int
    """
    Buy-side order-book depth
    """
    created_at: Optional[datetime]
    """
    Created time
    """
    updated_at: Optional[datetime]
    """
    Last updated time
    """
    settlement_currency: str
    """
    Settlement currency
    """
    expire_time: Optional[datetime]
    """
    Expiry time
    """
    gtd: str
    """
    Expiry date (`YYYY-MM-DD`, GTD)
    """
    grid_sub_orders: List[GridOrderSubOrder]
    """
    Triggered sub-orders
    """
    sub_has_more: bool
    """
    Whether there are more sub-orders to page
    """
    grid_order_history: List[GridOrderHistory]
    """
    Lifecycle history entries
    """
    history_has_more: bool
    """
    Whether there are more history entries to page
    """
    support_shortsell: bool
    """
    Whether short selling is allowed
    """
    rth: int
    """
    Regular trading hours flag
    """
    grid_order_type_up: str
    """
    Sell-side grid order type (`GMO` / `GLO` / `GTG`)
    """
    grid_order_type_down: str
    """
    Buy-side grid order type (`GMO` / `GLO` / `GTG`)
    """

class TriggerOrder:
    """
    A grid trigger-history entry (one triggered order)
    """

    id: str
    """
    Triggered order ID
    """
    status: str
    """
    Order status
    """
    name: str
    """
    Stock name
    """
    symbol: str
    """
    Security symbol (e.g. `700.HK`)
    """
    price: Optional[Decimal]
    """
    Order price
    """
    quantity: Optional[Decimal]
    """
    Order quantity
    """
    executed_price: Optional[Decimal]
    """
    Executed average price
    """
    executed_qty: Optional[Decimal]
    """
    Executed total quantity
    """
    submitted_at: Optional[datetime]
    """
    Submitted time
    """
    action: int
    """
    Buy / sell direction
    """
    order_type: str
    """
    Order type
    """
    trigger_price: Optional[Decimal]
    """
    Trigger price
    """
    msg: str
    """
    Rejection reason, if any
    """
    currency: str
    """
    Settlement currency
    """
    last_done: Optional[Decimal]
    """
    Latest quote price
    """
    updated_at: Optional[datetime]
    """
    Last updated time
    """
    time_in_force: Type[GridTimeInForce]
    """
    Time in force
    """
    gtd: str
    """
    Expiry date (`YYYY-MM-DD`, GTD)
    """
    trigger_at: Optional[datetime]
    """
    Trigger time
    """
    trigger_status: int
    """
    Conditional trigger status
    """

class GridBidSize:
    """
    A price-step (bid-size) rule entry from the symbol-info response
    """

    str_proceed: Optional[Decimal]
    """
    Range start price (inclusive)
    """
    end_proceed: Optional[Decimal]
    """
    Range end price
    """
    bid_size: Optional[Decimal]
    """
    Price step within the range
    """

class GridChannelInfo:
    """
    Channel / authorization info nested in the symbol-info response
    """

    strategy_granted: bool
    """
    Whether the strategy compliance authorization has been granted
    """
    support_rth: bool
    """
    Whether the RTH toggle is supported
    """
    currency: str
    """
    Trading currency
    """
    settlement_currency: List[str]
    """
    Supported settlement currencies
    """

class GridSymbolInfo:
    """
    Security (symbol) info (`/v1/orders/info`) used to build a grid order
    """

    name: str
    """
    Security name
    """
    last_done: Optional[Decimal]
    """
    Latest quote price
    """
    lot_size: Optional[Decimal]
    """
    Board lot size
    """
    buy_lot_size: Optional[Decimal]
    """
    Buy-side board lot size
    """
    sell_lot_size: Optional[Decimal]
    """
    Sell-side board lot size
    """
    bid_sizes: List[GridBidSize]
    """
    Price-step (bid-size) rule table
    """
    channel_info: GridChannelInfo
    """
    Channel / authorization info (strategy grant, RTH, currencies)
    """

class GridOrdersResponse:
    """
    Response for get grid trading orders (list) request
    """

    grid_order: List[GridOrder]
    """
    Grid orders
    """
    has_more: bool
    """
    Whether there are more pages
    """

class GridTriggerHistoryResponse:
    """
    Response for get grid trading trigger history request
    """

    trigger_orders: List[TriggerOrder]
    """
    Trigger history entries
    """
    has_more: bool
    """
    Whether there are more pages
    """

class GridContext:
    """
    Grid trading management context (REST-only).

    Args:
        config: Configuration object
    """

    def __init__(self, config: Config) -> None: ...
    def submit(
        self,
        symbol: str,
        settlement_currency: str,
        grid_trading_rule: GridTradeRule,
    ) -> SubmitGridOrderResponse:
        """
        Submit a grid trading order

        Args:
            symbol: Security symbol (e.g. `700.HK`)
            settlement_currency: Settlement currency
            grid_trading_rule: Grid trading rule

        Returns:
            Submit grid order response
        """

    def replace(self, order_id: str, grid_trading_rule: GridTradeRule) -> None:
        """
        Replace (modify) a grid trading order

        Args:
            order_id: Grid master order ID
            grid_trading_rule: Grid trading rule
        """

    def list(
        self,
        page: Optional[int] = None,
        limit: Optional[int] = None,
        market: Optional[Type[Market]] = None,
        status: Optional[str] = None,
        symbol: Optional[str] = None,
        sort_by: Optional[str] = None,
        sort_order: Optional[str] = None,
    ) -> GridOrdersResponse:
        """
        Get grid trading orders (paged list)

        Args:
            page: Page number
            limit: Page size
            market: Filter by market
            status: Filter by order status
            symbol: Filter by security symbol (e.g. `700.HK`)
            sort_by: Sort field
            sort_order: Sort order

        Returns:
            Grid orders response
        """

    def list_by_ids(self, order_ids: List[str]) -> List[GridOrder]:
        """
        Query grid trading orders by IDs

        Args:
            order_ids: Grid master order IDs

        Returns:
            Grid order list
        """

    def detail(
        self,
        order_id: str,
        history_id: Optional[str] = None,
        limit: Optional[int] = None,
    ) -> GridOrderDetail:
        """
        Get grid trading order detail (and paged history)

        Args:
            order_id: Grid master order ID
            history_id: History entry ID paging cursor
            limit: Page size

        Returns:
            Grid order detail
        """

    def trigger_history(
        self,
        grid_order_id: str,
        page: Optional[int] = None,
        limit: Optional[int] = None,
    ) -> GridTriggerHistoryResponse:
        """
        Get grid trading trigger history

        Args:
            grid_order_id: Grid master order ID
            page: Page number
            limit: Page size

        Returns:
            Grid trigger history response
        """

    def cancel(self, order_id: str) -> None:
        """
        Cancel a grid trading order

        Args:
            order_id: Grid master order ID
        """

    def suspend(self, order_id: str) -> None:
        """
        Suspend a grid trading order

        Args:
            order_id: Grid master order ID
        """

    def restart(self, order_id: str) -> None:
        """
        Restart a grid trading order

        Args:
            order_id: Grid master order ID
        """

    def symbol_info(self, symbol: str) -> GridSymbolInfo:
        """
        Get the security (symbol) info used to build a grid order (lot size,
        authorization flag, settlement currency, etc.).

        Args:
            symbol: Security symbol (e.g. `700.HK`)

        Returns:
            Grid symbol info
        """

class FundNavValue:
    """
    A fund net-asset-value data point (latest / historical)
    """

    change: str
    """
    Net value change
    """
    change_percent: str
    """
    Net value change percent
    """
    change_percent_format: str
    """
    Formatted change percent
    """
    counter_id: str
    """
    Fund counter id
    """
    counter_name: str
    """
    Fund name
    """
    currency: str
    """
    Currency
    """
    date_format: str
    """
    Formatted date
    """
    isin: str
    """
    ISIN
    """
    last_update_time: int
    """
    Last update time (unix seconds)
    """
    value: str
    """
    Net value
    """
    value_format: str
    """
    Formatted net value
    """

class FundPerformancePoint:
    """
    A recent performance point used by the hot-fund list
    """

    date: str
    """
    Date
    """
    last_done: str
    """
    Last done value
    """

class HotFund:
    """
    A hot-selling fund entry
    """

    asset_class: int
    """
    Asset class
    """
    asset_class_name: str
    """
    Asset class name
    """
    counter_id: str
    """
    Fund counter id
    """
    currency: str
    """
    Currency
    """
    earning_rate: str
    """
    Earning rate
    """
    fund_performances: List[FundPerformancePoint]
    """
    Recent performance points
    """
    name: str
    """
    Fund name
    """
    purchase_amount: str
    """
    Minimum purchase amount
    """
    recommendation_text: str
    """
    Recommendation text
    """
    risk_level: int
    """
    Risk level
    """
    risk_level_name: str
    """
    Risk level name
    """
    time_interval: str
    """
    Time interval of the earning rate
    """

class FundBrief:
    """
    A fund entry in the fund list
    """

    asset_class: int
    """
    Asset class
    """
    asset_class_name: str
    """
    Asset class name
    """
    code: str
    """
    Fund code
    """
    counter_id: str
    """
    Fund counter id
    """
    currency: str
    """
    Currency
    """
    description: str
    """
    Description
    """
    earning_rate: str
    """
    Earning rate
    """
    holding: bool
    """
    Whether the user is holding this fund
    """
    isin: str
    """
    ISIN
    """
    name: str
    """
    Fund name
    """
    product: str
    """
    Product
    """
    purchase_amount: str
    """
    Minimum purchase amount
    """
    recommendation_text: str
    """
    Recommendation text
    """
    risk_level: int
    """
    Risk level
    """
    risk_level_name: str
    """
    Risk level name
    """
    time_interval: str
    """
    Time interval of the earning rate
    """
    unit_value: str
    """
    Unit value
    """

class FundFilters:
    """
    Fund list filter options. Each list holds server-defined option objects
    exposed as raw JSON strings.
    """

    asset_class: List[str]
    """
    Asset class options (raw JSON strings)
    """
    company: List[str]
    """
    Company options (raw JSON strings)
    """
    currency: List[str]
    """
    Currency options (raw JSON strings)
    """
    industry_category_name: List[str]
    """
    Industry category options (raw JSON strings)
    """
    risk_level: List[str]
    """
    Risk level options (raw JSON strings)
    """

class FundAssetAllocationItem:
    """
    A single holding entry inside a fund's asset allocation
    """

    code: str
    """
    Security code
    """
    counter_id: str
    """
    Security counter id
    """
    name: str
    """
    Name
    """
    position_ratio: str
    """
    Position ratio
    """

class FundAssetAllocation:
    """
    A fund's asset allocation
    """

    asset_type: int
    """
    Asset type
    """
    lists: List[FundAssetAllocationItem]
    """
    Allocation entries
    """
    report_date: str
    """
    Report date
    """

class FundDetail:
    """
    Fund detail
    """

    additional_purchase_amount: str
    """
    Additional purchase amount
    """
    affirm_day: int
    """
    Affirm day
    """
    amount_affirm_day: str
    """
    Amount affirm day
    """
    asset_allocation: Optional[FundAssetAllocation]
    """
    Asset allocation
    """
    asset_class: int
    """
    Asset class
    """
    asset_class_name: str
    """
    Asset class name
    """
    bill_purchase_rate: str
    """
    Bill purchase rate
    """
    channel: str
    """
    Channel
    """
    close_period: str
    """
    Close period
    """
    code: str
    """
    Fund code
    """
    currency: str
    """
    Currency
    """
    cut_off_time: str
    """
    Cut off time
    """
    derivatives: bool
    """
    Whether it is a derivative
    """
    done_day: int
    """
    Done day
    """
    excess_return_fee: str
    """
    Excess return fee
    """
    gst_rate: str
    """
    GST rate
    """
    introduce: str
    """
    Introduction
    """
    is_cash_plus: bool
    """
    Whether it is a cash-plus fund
    """
    is_complex: bool
    """
    Whether it is a complex product
    """
    is_new_cash_plus: bool
    """
    Whether it is a new cash-plus fund
    """
    is_yinghebao: bool
    """
    Whether it is a Yinghebao fund
    """
    isin: str
    """
    ISIN
    """
    manage_rate: str
    """
    Management rate
    """
    manager: str
    """
    Manager
    """
    min_hold_cash: str
    """
    Minimum holding cash
    """
    min_hold_share: str
    """
    Minimum holding share
    """
    min_sell_share: str
    """
    Minimum sell share
    """
    month_raise_day: str
    """
    Month raise day
    """
    name: str
    """
    Fund name
    """
    nav_deadline: str
    """
    Net value deadline
    """
    no_load: bool
    """
    Whether it is no-load
    """
    open_date: str
    """
    Open date
    """
    open_period: str
    """
    Open period
    """
    product: str
    """
    Product
    """
    product_information_locals: str
    """
    Product information locals
    """
    profile: str
    """
    Profile
    """
    purchasable: int
    """
    Whether purchasable
    """
    purchase_affirm_day: str
    """
    Purchase affirm day
    """
    purchase_amount: str
    """
    Minimum purchase amount
    """
    purchase_rate: str
    """
    Purchase rate
    """
    rating: int
    """
    Rating
    """
    redeemable: int
    """
    Whether redeemable
    """
    redemption_advance_day: str
    """
    Redemption advance day
    """
    redemption_amount: str
    """
    Redemption amount
    """
    redemption_close_period_shows: str
    """
    Redemption close period text
    """
    redemption_done_day: str
    """
    Redemption done day
    """
    redemption_open_day_shows: str
    """
    Redemption open day text
    """
    risk_level: int
    """
    Risk level
    """
    risk_level_name: str
    """
    Risk level name
    """
    verify_status: int
    """
    Verify status
    """
    virtual_currency: bool
    """
    Whether it is a virtual currency fund
    """
    year_to_date_yield: str
    """
    Year to date yield
    """
    ytd_yield_type: int
    """
    Year to date yield type
    """

class FundAnalysis:
    """
    Fund analysis (level 1)
    """

    actual_period: int
    """
    Actual period
    """
    cost_level: str
    """
    Cost level (server-defined structure, raw JSON string)
    """
    return_ability: str
    """
    Return ability (server-defined structure, raw JSON string)
    """
    risk_ability: str
    """
    Risk ability (server-defined structure, raw JSON string)
    """
    updated_at: str
    """
    Updated at
    """
    value_for_money: str
    """
    Value for money (server-defined structure, raw JSON string)
    """
    visible: bool
    """
    Whether visible
    """

class FundAnalysisDetail:
    """
    Fund analysis detail (level 2)
    """

    actual_period: int
    """
    Actual period
    """
    available_periods: List[int]
    """
    Available periods
    """
    cost_level: str
    """
    Cost level (server-defined structure, raw JSON string)
    """
    return_ability: str
    """
    Return ability (server-defined structure, raw JSON string)
    """
    risk_ability: str
    """
    Risk ability (server-defined structure, raw JSON string)
    """
    updated_at: str
    """
    Updated at
    """
    value_for_money: str
    """
    Value for money (server-defined structure, raw JSON string)
    """
    visible: bool
    """
    Whether visible
    """

class FundTrendContrast:
    """
    A benchmark contrast series in a fund trend chart
    """

    benchmark_name: str
    """
    Benchmark name
    """
    performances: List[str]
    """
    Performance points (server-defined structure, raw JSON strings)
    """

class FundTrend:
    """
    Fund trend chart
    """

    actual_period: int
    """
    Actual period
    """
    available_periods: List[int]
    """
    Available periods
    """
    category_average_performances: List[str]
    """
    Category average performances (server-defined structure, raw JSON strings)
    """
    contrast_performances: Optional[FundTrendContrast]
    """
    Benchmark contrast performances
    """
    fund_performances: List[str]
    """
    Fund performances (server-defined structure, raw JSON strings)
    """

class FundNamedContrast:
    """
    A named contrast performance series
    """

    name: str
    """
    Series name
    """
    performances: List[str]
    """
    Performance points (server-defined structure, raw JSON strings)
    """

class FundPerformanceComparison:
    """
    Fund performance comparison
    """

    contrast_performances: List[FundNamedContrast]
    """
    Contrast performance series
    """
    fund_performances: List[str]
    """
    Fund performances (server-defined structure, raw JSON strings)
    """

class FundAnnualReturn:
    """
    A fund annual return entry
    """

    change_percent: str
    """
    Change percent
    """
    year: int
    """
    Year
    """

class FundQuarterlyReturn:
    """
    A fund quarterly return entry
    """

    change_percent: str
    """
    Change percent
    """
    quarter: int
    """
    Quarter
    """
    year: int
    """
    Year
    """

class FundPerformance:
    """
    A fund's detailed performance figures
    """

    annualized_return_five: str
    """
    Annualized return (5y)
    """
    annualized_return_one: str
    """
    Annualized return (1y)
    """
    annualized_return_ten: str
    """
    Annualized return (10y)
    """
    annualized_return_three: str
    """
    Annualized return (3y)
    """
    annualized_return_two: str
    """
    Annualized return (2y)
    """
    counter_id: str
    """
    Fund counter id
    """
    fund_name: str
    """
    Fund name
    """
    performance_rank_five_years: int
    """
    Rank (5y)
    """
    performance_rank_one_day: int
    """
    Rank (1d)
    """
    performance_rank_one_month: int
    """
    Rank (1m)
    """
    performance_rank_one_week: int
    """
    Rank (1w)
    """
    performance_rank_one_year: int
    """
    Rank (1y)
    """
    performance_rank_six_months: int
    """
    Rank (6m)
    """
    performance_rank_ten_years: int
    """
    Rank (10y)
    """
    performance_rank_three_months: int
    """
    Rank (3m)
    """
    performance_rank_three_years: int
    """
    Rank (3y)
    """
    performance_rank_two_years: int
    """
    Rank (2y)
    """
    performance_rank_ytd: int
    """
    Rank (ytd)
    """
    performance_return_five_years: str
    """
    Return (5y)
    """
    performance_return_one_day: str
    """
    Return (1d)
    """
    performance_return_one_month: str
    """
    Return (1m)
    """
    performance_return_one_week: str
    """
    Return (1w)
    """
    performance_return_one_year: str
    """
    Return (1y)
    """
    performance_return_six_months: str
    """
    Return (6m)
    """
    performance_return_ten_years: str
    """
    Return (10y)
    """
    performance_return_three_months: str
    """
    Return (3m)
    """
    performance_return_three_years: str
    """
    Return (3y)
    """
    performance_return_two_years: str
    """
    Return (2y)
    """
    performance_return_ytd: str
    """
    Return (ytd)
    """
    performance_total_five_years: int
    """
    Total peers (5y)
    """
    performance_total_one_day: int
    """
    Total peers (1d)
    """
    performance_total_one_month: int
    """
    Total peers (1m)
    """
    performance_total_one_week: int
    """
    Total peers (1w)
    """
    performance_total_one_year: int
    """
    Total peers (1y)
    """
    performance_total_six_months: int
    """
    Total peers (6m)
    """
    performance_total_ten_years: int
    """
    Total peers (10y)
    """
    performance_total_three_months: int
    """
    Total peers (3m)
    """
    performance_total_three_years: int
    """
    Total peers (3y)
    """
    performance_total_two_years: int
    """
    Total peers (2y)
    """
    performance_total_ytd: int
    """
    Total peers (ytd)
    """
    seven_days_annualized: str
    """
    Seven days annualized
    """
    ten_thousand_price: str
    """
    Ten thousand price
    """
    update_time: int
    """
    Update time (unix seconds)
    """

class FundHolding:
    """
    A single fund holding (top-10 holdings)
    """

    bond_type: str
    """
    Bond type
    """
    bond_type_name: str
    """
    Bond type name
    """
    country_name: str
    """
    Country name
    """
    holding_type: str
    """
    Holding type
    """
    industry_name: str
    """
    Industry name
    """
    market_value: str
    """
    Market value
    """
    maturity_date: str
    """
    Maturity date
    """
    name: str
    """
    Name
    """
    share_change: str
    """
    Share change
    """
    share_change_percent: str
    """
    Share change percent
    """
    shares: str
    """
    Shares
    """
    weighting: str
    """
    Weighting
    """

class FundHoldings:
    """
    A fund's top-10 holdings
    """

    holdings: List[FundHolding]
    """
    Holding entries
    """
    report_date: str
    """
    Report date
    """
    weighting: str
    """
    Total weighting
    """

class FundStockHolding:
    """
    A stock held by the fund (reverse lookup)
    """

    code: str
    """
    Stock code
    """
    counter_id: str
    """
    Stock counter id
    """
    currency: str
    """
    Currency
    """
    name: str
    """
    Stock name
    """
    position_ratio: str
    """
    Position ratio
    """
    report_date: str
    """
    Report date
    """

class FundHoldingPosition:
    """
    A single fund position held by the user

    Named ``FundHoldingPosition`` to avoid a name clash with the trade
    channel's existing ``FundPosition`` class.
    """

    amount: str
    """
    Holding amount
    """
    counter_id: str
    """
    Fund counter id
    """
    currency: str
    """
    Currency
    """
    freeze_units: str
    """
    Frozen units
    """
    holding_profit: str
    """
    Holding profit
    """
    holding_units: str
    """
    Holding units
    """
    name: str
    """
    Fund name
    """
    recent_profit: str
    """
    Recent profit
    """
    recent_trading_day: int
    """
    Recent trading day (unix seconds)
    """
    sum_recent_profit: str
    """
    Accumulated recent profit
    """

class FundPositions:
    """
    The user's fund positions overview
    """

    account_channel: str
    """
    Account channel
    """
    list: List[FundHoldingPosition]
    """
    Position entries
    """
    pending_buy_orders: str
    """
    Pending buy orders amount
    """
    recent_trading_day: int
    """
    Recent trading day (unix seconds)
    """
    sold_pending_credit_orders: str
    """
    Sold pending credit orders amount
    """

class FundDatedValue:
    """
    A dated value point
    """

    date: int
    """
    Date (unix seconds)
    """
    value: str
    """
    Value
    """

class FundUnitValue:
    """
    A fund unit-value point (position view)
    """

    date: int
    """
    Date (unix seconds)
    """
    day_increase_rate: str
    """
    Day increase rate
    """
    total_value: str
    """
    Total value
    """
    unit_value: str
    """
    Unit value
    """

class FundPositionDetailValues:
    """
    Detail values of a single fund position
    """

    amount: str
    """
    Amount
    """
    currency: str
    """
    Currency
    """
    holding_cost: str
    """
    Holding cost
    """
    holding_profit: str
    """
    Holding profit
    """
    holding_profit_rate: str
    """
    Holding profit rate
    """
    holding_units: str
    """
    Holding units
    """
    holding_value: str
    """
    Holding value
    """
    pending_buy_value: str
    """
    Pending buy value
    """
    pending_sell_value: str
    """
    Pending sell value
    """
    profit_amount_accum_td: str
    """
    Accumulated profit (to date)
    """
    profit_amount_accum_td_rate: str
    """
    Accumulated profit rate (to date)
    """
    recent_profit: str
    """
    Recent profit
    """
    recent_tradingday: int
    """
    Recent trading day (unix seconds)
    """
    recent_unit_value: str
    """
    Recent unit value
    """
    sold_pending_confirm_units: str
    """
    Sold pending-confirm units
    """

class FundPositionDetail:
    """
    Detail of a single fund position
    """

    detail_values: Optional[FundPositionDetailValues]
    """
    Detail values
    """
    sum_profit: List[FundDatedValue]
    """
    Accumulated profit series
    """
    ut_value: List[FundUnitValue]
    """
    Unit value series
    """

class FundPositionPerformance:
    """
    Performance figures for a held fund
    """

    annualized_return_five: str
    """
    Annualized return (5y)
    """
    annualized_return_one: str
    """
    Annualized return (1y)
    """
    annualized_return_ten: str
    """
    Annualized return (10y)
    """
    annualized_return_three: str
    """
    Annualized return (3y)
    """
    annualized_return_two: str
    """
    Annualized return (2y)
    """
    counter_id: str
    """
    Fund counter id
    """
    fund_name: str
    """
    Fund name
    """
    performance_return_five_years: str
    """
    Return (5y)
    """
    performance_return_one_day: str
    """
    Return (1d)
    """
    performance_return_one_month: str
    """
    Return (1m)
    """
    performance_return_one_week: str
    """
    Return (1w)
    """
    performance_return_one_year: str
    """
    Return (1y)
    """
    performance_return_six_months: str
    """
    Return (6m)
    """
    performance_return_ten_years: str
    """
    Return (10y)
    """
    performance_return_three_months: str
    """
    Return (3m)
    """
    performance_return_three_years: str
    """
    Return (3y)
    """
    performance_return_two_years: str
    """
    Return (2y)
    """
    performance_return_ytd: str
    """
    Return (ytd)
    """
    update_time: int
    """
    Update time (unix seconds)
    """

class FundPositionProfits:
    """
    The user's cumulative profit for a held fund
    """

    currency: str
    """
    Currency
    """
    history_value: List[FundDatedValue]
    """
    Profit series
    """
    last_update_time: int
    """
    Last update time (unix seconds)
    """
    sum_profit: str
    """
    Total profit
    """

class FundPositionNav:
    """
    A held-fund net-value point (position view)
    """

    change: str
    """
    Net value change
    """
    change_percent: str
    """
    Net value change percent
    """
    counter_id: str
    """
    Fund counter id
    """
    counter_name: str
    """
    Fund name
    """
    last_update_time: int
    """
    Last update time (unix seconds)
    """
    value: str
    """
    Net value
    """

class FundDividend:
    """
    A cash dividend record for a held fund
    """

    amount: str
    """
    Amount
    """
    counter_id: str
    """
    Fund counter id
    """
    currency: str
    """
    Currency
    """
    date: int
    """
    Date (unix seconds)
    """
    div_method: str
    """
    Dividend method
    """
    name: str
    """
    Fund name
    """

class FundDividends:
    """
    The user's dividend records for a held fund
    """

    currency: str
    """
    Currency
    """
    div_cash_infos: List[FundDividend]
    """
    Dividend records
    """
    lastest_date: int
    """
    Latest dividend date (unix seconds)
    """
    total_div_cash: str
    """
    Total cash dividend
    """

class FundOrder:
    """
    A fund order (list view)
    """

    action: str
    """
    Action (buy/sell)
    """
    amount: str
    """
    Amount
    """
    counter_id: str
    """
    Fund counter id
    """
    created_at: int
    """
    Created at (unix seconds)
    """
    currency: str
    """
    Currency
    """
    fund_name: str
    """
    Fund name
    """
    id: int
    """
    Order id
    """
    is_auto: bool
    """
    Whether it is an auto (DCA) order
    """
    net_worth: str
    """
    Net worth
    """
    product_type: str
    """
    Product type
    """
    state: str
    """
    State
    """
    state_desc: str
    """
    State description
    """
    units: str
    """
    Units
    """

class FundOrderKeyword:
    """
    A keyword block in a fund order detail
    """

    content: str
    """
    Content
    """
    group: str
    """
    Group
    """
    key: str
    """
    Key
    """
    line_strategy: str
    """
    Line strategy
    """
    title: str
    """
    Title
    """

class FundOrderStage:
    """
    A processing stage in a fund order detail
    """

    desc: str
    """
    Description
    """
    key: str
    """
    Key
    """
    link: str
    """
    Link
    """
    link_text: str
    """
    Link text
    """
    progress: str
    """
    Progress
    """
    stage: str
    """
    Stage
    """

class FundOrderInfo:
    """
    The full information of a fund order
    """

    aaid: int
    """
    Account id
    """
    account_channel: str
    """
    Account channel
    """
    action: str
    """
    Action (buy/sell)
    """
    amount: str
    """
    Amount
    """
    channel: str
    """
    Channel
    """
    counter_id: str
    """
    Fund counter id
    """
    created_at: int
    """
    Created at (unix seconds)
    """
    currency: str
    """
    Currency
    """
    dividend_option: str
    """
    Dividend option
    """
    eq_at: int
    """
    Equity time (unix seconds)
    """
    fee: str
    """
    Fee
    """
    fund_name: str
    """
    Fund name
    """
    fund_source: str
    """
    Fund source
    """
    histories: str
    """
    Histories
    """
    id: int
    """
    Order id
    """
    message: str
    """
    Message
    """
    net_worth: str
    """
    Net worth
    """
    price_at: int
    """
    Price time (unix seconds)
    """
    processed_at: int
    """
    Processed at (unix seconds)
    """
    product_type: str
    """
    Product type
    """
    repurchaseable: bool
    """
    Whether repurchaseable
    """
    sale_proceeds: str
    """
    Sale proceeds
    """
    sales_charge: str
    """
    Sales charge
    """
    sales_price: str
    """
    Sales price
    """
    sales_unit: str
    """
    Sales unit
    """
    state: str
    """
    State
    """
    state_desc: str
    """
    State description
    """
    status: int
    """
    Status
    """
    status_ex: int
    """
    Extended status
    """
    t_description: str
    """
    T+ description
    """
    time_partition: str
    """
    Time partition
    """
    total_amount: str
    """
    Total amount
    """
    transaction_at: int
    """
    Transaction at (unix seconds)
    """
    units: str
    """
    Units
    """
    withdraw_at: int
    """
    Withdraw at (unix seconds)
    """
    withdrawable: bool
    """
    Whether withdrawable
    """

class FundOrderDetail:
    """
    Fund order detail
    """

    keywords: List[FundOrderKeyword]
    """
    Keyword blocks
    """
    order: Optional[FundOrderInfo]
    """
    The order
    """
    stages: List[FundOrderStage]
    """
    Processing stages
    """

class FundTransaction:
    """
    A fund transaction / cash-flow record
    """

    amount: str
    """
    Amount
    """
    category: str
    """
    Category
    """
    created_at: int
    """
    Created at (unix seconds)
    """
    currency: str
    """
    Currency
    """
    description: str
    """
    Description
    """
    detail_created_at: int
    """
    Detail created at (unix seconds)
    """
    detail_type: str
    """
    Detail type
    """
    done_at: int
    """
    Done at (unix seconds)
    """
    quantity_description: str
    """
    Quantity description
    """
    redirect_page: str
    """
    Redirect page
    """
    redirect_page_v2: str
    """
    Redirect page (v2)
    """
    ref_no: str
    """
    Reference number
    """
    stock_quantity: str
    """
    Stock quantity
    """
    tx_type: str
    """
    Transaction type
    """
    type_name: str
    """
    Type name
    """

class FundOrderValidation:
    """
    The result of validating a fund order
    """

    auth_token: str
    """
    Auth token to carry into submit
    """
    eval_address: str
    """
    Risk-assessment eval address
    """
    fund_risk_level: int
    """
    Fund risk level
    """
    msg: str
    """
    Message
    """
    user_pi: int
    """
    User PI status
    """
    user_risk_level: int
    """
    User risk level
    """

class FundOrderSubmitResponse:
    """
    The result of submitting a fund order
    """

    action: str
    """
    Action (buy/sell)
    """
    amount: str
    """
    Amount
    """
    counter_id: str
    """
    Fund counter id
    """
    created_at: int
    """
    Created at (unix seconds)
    """
    fund_name: str
    """
    Fund name
    """
    id: int
    """
    Order id
    """
    msg: str
    """
    Message
    """
    status: int
    """
    Status
    """
    units: str
    """
    Units
    """

class FundContext:
    """
    Fund (mutual fund) channel context (REST-only).

    Args:
        config: Configuration object
    """

    def __init__(self, config: Config) -> None: ...
    def hot_funds(self) -> List[HotFund]:
        """
        Get the hot-selling fund list

        Returns:
            Hot-selling fund list
        """

    def funds(
        self,
        filter: Optional[str] = None,
        quick_ids: Optional[List[int]] = None,
        time_interval: Optional[List[str]] = None,
    ) -> List[FundBrief]:
        """
        Get the fund list

        Args:
            filter: Server-defined filter object encoded as a JSON string
            quick_ids: Quick-filter ids
            time_interval: Earning-rate time intervals

        Returns:
            Fund list
        """

    def filters(self) -> FundFilters:
        """
        Get the fund list filter options

        Returns:
            Fund list filter options
        """

    def detail(self, counter_id: str) -> FundDetail:
        """
        Get fund detail

        Args:
            counter_id: Fund counter id

        Returns:
            Fund detail
        """

    def analysis(self, counter_id: str, period: Optional[int] = None) -> FundAnalysis:
        """
        Get fund analysis (level 1)

        Args:
            counter_id: Fund counter id
            period: Analysis period

        Returns:
            Fund analysis
        """

    def analysis_detail(
        self, counter_id: str, period: Optional[int] = None
    ) -> FundAnalysisDetail:
        """
        Get fund analysis detail (level 2)

        Args:
            counter_id: Fund counter id
            period: Analysis period

        Returns:
            Fund analysis detail
        """

    def trend(self, counter_id: str, period: Optional[int] = None) -> FundTrend:
        """
        Get fund trend chart

        Args:
            counter_id: Fund counter id
            period: Analysis period

        Returns:
            Fund trend chart
        """

    def annual_returns(
        self, counter_id: str, page: Optional[int] = None, size: Optional[int] = None
    ) -> List[FundAnnualReturn]:
        """
        Get fund annual returns

        Args:
            counter_id: Fund counter id
            page: Page number
            size: Page size

        Returns:
            Fund annual returns
        """

    def quarterly_returns(
        self, counter_id: str, page: Optional[int] = None, size: Optional[int] = None
    ) -> List[FundQuarterlyReturn]:
        """
        Get fund quarterly returns

        Args:
            counter_id: Fund counter id
            page: Page number
            size: Page size

        Returns:
            Fund quarterly returns
        """

    def performance(self, counter_id: str) -> List[FundPerformance]:
        """
        Get fund performance figures

        Args:
            counter_id: Fund counter id

        Returns:
            Fund performance figures
        """

    def performance_comparison(
        self, counter_id: str, period: Optional[int] = None
    ) -> FundPerformanceComparison:
        """
        Get fund performance comparison

        Args:
            counter_id: Fund counter id
            period: Analysis period

        Returns:
            Fund performance comparison
        """

    def nav(self, counter_id: str) -> List[FundNavValue]:
        """
        Get fund latest net value

        Args:
            counter_id: Fund counter id

        Returns:
            Fund latest net value
        """

    def nav_history(
        self, counter_id: str, page: Optional[int] = None, size: Optional[int] = None
    ) -> List[FundNavValue]:
        """
        Get fund historical net value (paged)

        Args:
            counter_id: Fund counter id
            page: Page number
            size: Page size

        Returns:
            Fund historical net value
        """

    def nav_range(
        self,
        counter_id: str,
        month_before: Optional[int] = None,
        year_before: Optional[int] = None,
    ) -> List[FundNavValue]:
        """
        Get fund historical net value by relative time range

        Args:
            counter_id: Fund counter id
            month_before: Number of months before now
            year_before: Number of years before now

        Returns:
            Fund historical net value
        """

    def holdings(self, counter_id: str, scene: Optional[int] = None) -> FundHoldings:
        """
        Get a fund's top-10 holdings

        Args:
            counter_id: Fund counter id
            scene: Scene

        Returns:
            Fund top-10 holdings
        """

    def stock_holdings(
        self, counter_id: str, limit: Optional[int] = None
    ) -> List[FundStockHolding]:
        """
        Get the stocks held by a fund (reverse lookup)

        Args:
            counter_id: Fund counter id
            limit: Maximum number of stocks to return

        Returns:
            Stocks held by the fund
        """

    def positions(
        self, account_channel: Optional[str] = None, aaid: Optional[int] = None
    ) -> FundPositions:
        """
        Get the user's fund positions overview

        Args:
            account_channel: Account channel
            aaid: Account id

        Returns:
            Fund positions overview
        """

    def position(
        self,
        counter_id: str,
        account_channel: Optional[str] = None,
        aaid: Optional[int] = None,
        start: Optional[str] = None,
        end: Optional[str] = None,
    ) -> FundPositionDetail:
        """
        Get the user's single fund position detail

        Args:
            counter_id: Fund counter id
            account_channel: Account channel
            aaid: Account id
            start: Range start
            end: Range end

        Returns:
            Fund position detail
        """

    def position_performance(self, counter_id: str) -> List[FundPositionPerformance]:
        """
        Get the performance figures of a held fund

        Args:
            counter_id: Fund counter id

        Returns:
            Performance figures of the held fund
        """

    def position_profits(
        self,
        counter_id: str,
        account_channel: Optional[str] = None,
        aaid: Optional[int] = None,
        start: Optional[str] = None,
        end: Optional[str] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> FundPositionProfits:
        """
        Get the cumulative-profit series of a held fund

        Args:
            counter_id: Fund counter id
            account_channel: Account channel
            aaid: Account id
            start: Range start
            end: Range end
            page: Page number
            size: Page size

        Returns:
            Cumulative-profit series of the held fund
        """

    def position_nav(
        self,
        counter_id: str,
        month_before: Optional[int] = None,
        year_before: Optional[int] = None,
    ) -> List[FundPositionNav]:
        """
        Get the net-value history of a held fund

        Args:
            counter_id: Fund counter id
            month_before: Number of months before now
            year_before: Number of years before now

        Returns:
            Net-value history of the held fund
        """

    def position_dividends(
        self,
        counter_id: str,
        account_channel: Optional[str] = None,
        aaid: Optional[int] = None,
        currency: Optional[str] = None,
        start: Optional[int] = None,
        end: Optional[int] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> FundDividends:
        """
        Get the dividend records of a held fund

        Args:
            counter_id: Fund counter id
            account_channel: Account channel
            aaid: Account id
            currency: Currency
            start: Range start (unix seconds)
            end: Range end (unix seconds)
            page: Page number
            size: Page size

        Returns:
            Dividend records of the held fund
        """

    def orders(
        self,
        counter_ids: Optional[List[str]] = None,
        actions: Optional[str] = None,
        states: Optional[str] = None,
        currency: Optional[str] = None,
        start: Optional[int] = None,
        end: Optional[int] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[FundOrder]:
        """
        Get the user's fund orders (also serves as the trade/execution record)

        Args:
            counter_ids: Filter by fund counter ids
            actions: Filter by actions (comma-separated)
            states: Filter by states (comma-separated)
            currency: Filter by currency
            start: Range start (unix seconds)
            end: Range end (unix seconds)
            page: Page number
            size: Page size

        Returns:
            Fund orders
        """

    def order(self, order_id: int) -> FundOrderDetail:
        """
        Get a fund order detail

        Args:
            order_id: Order id

        Returns:
            Fund order detail
        """

    def transactions(
        self,
        account_channel: Optional[str] = None,
        business_type: Optional[str] = None,
        category: Optional[str] = None,
        currencies: Optional[str] = None,
        start: Optional[int] = None,
        end: Optional[int] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[FundTransaction]:
        """
        Get the user's fund transactions (cash-flow records)

        Args:
            account_channel: Account channel
            business_type: Business type
            category: Category
            currencies: Currencies (comma-separated)
            start: Range start (unix seconds)
            end: Range end (unix seconds)
            page: Page number
            size: Page size

        Returns:
            Fund transactions
        """

    def validate_order(
        self,
        counter_id: str,
        action: str,
        currency: str,
        amount: Optional[str] = None,
        units: Optional[str] = None,
        dividend_option: Optional[int] = None,
        fund_source: Optional[int] = None,
        account_channel: Optional[str] = None,
    ) -> FundOrderValidation:
        """
        Validate a fund order before submitting

        Args:
            counter_id: Fund counter id
            action: Action (buy/sell)
            currency: Currency
            amount: Amount (for amount-based orders)
            units: Units (for unit-based orders)
            dividend_option: Dividend option
            fund_source: Fund source
            account_channel: Account channel

        Returns:
            Fund order validation result
        """

    def submit_order(
        self,
        counter_id: str,
        action: str,
        currency: str,
        amount: Optional[str] = None,
        units: Optional[str] = None,
        dividend_option: Optional[int] = None,
        fee: Optional[str] = None,
        is_sell_all: Optional[bool] = None,
        remark: Optional[str] = None,
        trade_method: Optional[int] = None,
    ) -> FundOrderSubmitResponse:
        """
        Submit a fund order (buy / sell)

        Args:
            counter_id: Fund counter id
            action: Action (buy/sell)
            currency: Currency
            amount: Amount (for amount-based orders)
            units: Units (for unit-based orders)
            dividend_option: Dividend option
            fee: Fee
            is_sell_all: Whether to sell all
            remark: Remark
            trade_method: Trade method

        Returns:
            Fund order submit result
        """

    def cancel_order(self, order_id: int) -> None:
        """
        Cancel (withdraw) a fund order

        Args:
            order_id: Order id
        """

class AsyncTradeContext:
    """
    Async trade context for use with asyncio. Create via `AsyncTradeContext.create(config)` and await inside asyncio.
    Callbacks (set_on_order_changed) are set the same way as the sync TradeContext; all I/O methods return awaitables.
    """

    @classmethod
    def create(
        cls: Type[AsyncTradeContext], config: Config, loop_: Optional[Any] = None
    ) -> AsyncTradeContext:
        """
        Create an async trade context.

        Args:
            config: Configuration object.
            loop_: Optional event loop; pass asyncio.get_running_loop() when using async callbacks.

        Returns:
            AsyncTradeContext instance.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncTradeContext

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.today_orders()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def set_on_order_changed(
        self,
        callback: Callable[[PushOrderChanged], None]
        | Callable[[PushOrderChanged], Coroutine[Any, Any, None]],
    ) -> None:
        """Set order changed callback; called when order changed event is received. Callback may be sync or async (async is scheduled on the event loop)."""
        ...

    def subscribe(self, topics: List[Type[TopicType]]) -> Awaitable[None]:
        """
        Subscribe to topics (e.g. TopicType.Private). Returns an awaitable; must be awaited in asyncio.

        Args:
            topics: Topic list.

        Examples:
            ::

                import asyncio
                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, (
                    AsyncTradeContext,
                    Config,
                    OrderSide,
                    OrderType,
                    TimeInForceType,
                    PushOrderChanged,
                    TopicType,
                )

                def on_order_changed(event: PushOrderChanged):
                    print(event)

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    ctx.set_on_order_changed(on_order_changed)
                    await ctx.subscribe([TopicType.Private])
                    resp = await ctx.submit_order(
                        symbol="700.HK",
                        order_type=OrderType.LO,
                        side=OrderSide.Buy,
                        submitted_quantity=Decimal(200),
                        time_in_force=TimeInForceType.Day,
                        submitted_price=Decimal(50),
                        remark="Hello from Python SDK",
                    )
                    print(resp)
                    await asyncio.sleep(5)

                asyncio.run(main())
        """
        ...

    def unsubscribe(self, topics: List[Type[TopicType]]) -> Awaitable[None]:
        """
        Unsubscribe from topics. Returns an awaitable.

        Args:
            topics: Topic list.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config, TopicType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    await ctx.subscribe([TopicType.Private])
                    await ctx.unsubscribe([TopicType.Private])

                asyncio.run(main())
        """
        ...

    def history_executions(
        self,
        symbol: Optional[str] = None,
        start_at: Optional[datetime] = None,
        end_at: Optional[datetime] = None,
    ) -> Awaitable[List[Execution]]:
        """
        Get history executions. Optional filters: symbol, start_at, end_at. Returns an awaitable that resolves to execution list.

        ``side`` may be ``OrderSide.Unknown`` on Longbridge US accounts.

        Args:
            symbol: Filter by security code.
            start_at: Start time.
            end_at: End time.

        Examples:
            ::

                import asyncio
                import datetime
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.history_executions(
                        symbol="700.HK",
                        start_at=datetime.datetime(2022, 5, 9),
                        end_at=datetime.datetime(2022, 5, 12),
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def today_executions(
        self, symbol: Optional[str] = None, order_id: Optional[str] = None
    ) -> Awaitable[List[Execution]]:
        """
        Get today executions. Optional filters: symbol, order_id. Returns an awaitable that resolves to execution list.

        Args:
            symbol: Filter by security code.
            order_id: Filter by order ID.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.today_executions(symbol="700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def all_executions(
        self,
        symbol: Optional[str] = None,
        order_id: Optional[str] = None,
        start_at: Optional[datetime] = None,
        end_at: Optional[datetime] = None,
        page: Optional[int] = None,
    ) -> Awaitable[AllExecutionsResponse]:
        """
        Get all executions. Returns an awaitable that resolves to AllExecutionsResponse.

        AP accounts only: US data-center accounts get a region error; use ``history_executions`` instead.

        Args:
            symbol: Filter by security code.
            order_id: Filter by order ID.
            start_at: Start time filter.
            end_at: End time filter.
            page: Page number.
        """
        ...

    def history_orders(
        self,
        symbol: Optional[str] = None,
        status: Optional[List[Type[OrderStatus]]] = None,
        side: Optional[Type[OrderSide]] = None,
        market: Optional[Type[Market]] = None,
        start_at: Optional[datetime] = None,
        end_at: Optional[datetime] = None,
    ) -> Awaitable[List[Order]]:
        """
        Get history orders with optional filters. Returns an awaitable that resolves to order list.

        Args:
            symbol: Filter by security code.
            status: Filter by order status.
            side: Filter by order side.
            market: Filter by market type.
            start_at: Start time.
            end_at: End time.

        Examples:
            ::

                import asyncio
                import datetime
                from longbridge.openapi import OAuthBuilder, (
                    AsyncTradeContext,
                    Config,
                    OrderStatus,
                    OrderSide,
                    Market,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.history_orders(
                        symbol="700.HK",
                        status=[OrderStatus.Filled, OrderStatus.New],
                        side=OrderSide.Buy,
                        market=Market.HK,
                        start_at=datetime.datetime(2022, 5, 9),
                        end_at=datetime.datetime(2022, 5, 12),
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def today_orders(
        self,
        symbol: Optional[str] = None,
        status: Optional[List[Type[OrderStatus]]] = None,
        side: Optional[Type[OrderSide]] = None,
        market: Optional[Type[Market]] = None,
        order_id: Optional[str] = None,
        is_attached: bool = False,
    ) -> Awaitable[List[Order]]:
        """
        Get today orders with optional filters. Returns an awaitable that resolves to order list.

        Args:
            symbol: Filter by security code.
            status: Filter by order status.
            side: Filter by order side.
            market: Filter by market type.
            order_id: Filter by order ID.
            is_attached: When set together with order_id, indicates that order_id is an attached sub-order ID. The server will look up using the attached order ID instead of treating it as a regular order ID. Has no effect without order_id.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, (
                    AsyncTradeContext,
                    Config,
                    OrderStatus,
                    OrderSide,
                    Market,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.today_orders(
                        symbol="700.HK",
                        status=[OrderStatus.Filled, OrderStatus.New],
                        side=OrderSide.Buy,
                        market=Market.HK,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def replace_order(
        self,
        order_id: str,
        quantity: Decimal,
        price: Optional[Decimal] = None,
        trigger_price: Optional[Decimal] = None,
        limit_offset: Optional[Decimal] = None,
        trailing_amount: Optional[Decimal] = None,
        trailing_percent: Optional[Decimal] = None,
        limit_depth_level: Optional[int] = None,
        trigger_count: Optional[int] = None,
        monitor_price: Optional[Decimal] = None,
        remark: Optional[str] = None,
        attached_params: Optional[ReplaceAttachedParams] = None,
        delayed_until: Optional[datetime] = None,
        clear_delayed_until: bool = False,
    ) -> Awaitable[None]:
        """
        Replace order. Returns an awaitable. Same parameters as sync TradeContext.replace_order.

        Args:
            order_id: Order ID.
            quantity: Replaced quantity.
            price: Replaced price.
            trigger_price: Trigger price (LIT/MIT order).
            limit_offset: Limit offset amount (TSLPAMT/TSLPPCT).
            trailing_amount: Trailing amount (TSLPAMT/TSMAMT).
            trailing_percent: Trailing percent (TSLPPCT/TSMPCT).
            limit_depth_level: Limit depth level.
            trigger_count: Trigger count.
            monitor_price: Monitor price.
            remark: Remark (max 64 characters).
            attached_params: Attached order parameters.
            delayed_until: New time-condition submit time (later than now, at most 90 days ahead); ``None`` keeps the current time condition. Pass a timezone-aware datetime; a naive one is read as UTC (``Order.delayed_until`` is naive local time, so call ``.astimezone()`` on it before passing it back).
            clear_delayed_until: Clear the time condition, turning the order into a regular order (takes precedence over ``delayed_until``).

        Examples:
            ::

                import asyncio
                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    await ctx.replace_order(
                        order_id="709043056541253632",
                        quantity=Decimal(100),
                        price=Decimal(100),
                    )

                asyncio.run(main())
        """
        ...

    def submit_order(
        self,
        symbol: str,
        order_type: Type[OrderType],
        side: Type[OrderSide],
        submitted_quantity: Decimal,
        time_in_force: Type[TimeInForceType],
        submitted_price: Optional[Decimal] = None,
        trigger_price: Optional[Decimal] = None,
        limit_offset: Optional[Decimal] = None,
        trailing_amount: Optional[Decimal] = None,
        trailing_percent: Optional[Decimal] = None,
        expire_date: Optional[date] = None,
        outside_rth: Optional[Type[OutsideRTH]] = None,
        limit_depth_level: Optional[int] = None,
        trigger_count: Optional[int] = None,
        monitor_price: Optional[Decimal] = None,
        remark: Optional[str] = None,
        client_request_id: Optional[str] = None,
        attached_params: Optional[SubmitAttachedParams] = None,
        delayed_until: Optional[datetime] = None,
    ) -> Awaitable[SubmitOrderResponse]:
        """
        Submit order. Returns an awaitable that resolves to SubmitOrderResponse. Same parameters as sync TradeContext.submit_order.

        Args:
            symbol: Security code.
            order_type: Order type.
            side: Order side.
            submitted_quantity: Submitted quantity.
            time_in_force: Time in force type.
            submitted_price: Submitted price.
            trigger_price: Trigger price (LIT/MIT).
            limit_offset: Limit offset amount (TSLPAMT/TSLPPCT).
            trailing_amount: Trailing amount (TSLPAMT/TSMAMT).
            trailing_percent: Trailing percent (TSLPPCT/TSMPCT).
            expire_date: Long term order expire date (required when time_in_force is GoodTilDate).
            outside_rth: Enable or disable outside regular trading hours.
            limit_depth_level: Limit depth level.
            trigger_count: Trigger count.
            monitor_price: Monitor price.
            remark: Remark (max 64 characters).
            client_request_id: Idempotent request ID. If not specified, idempotency control is skipped. The server caches this ID for 10 minutes to prevent duplicate orders.
            attached_params: Attached order parameters.
            delayed_until: Time-condition submit time. The order is held in ``DelayedNotReported`` status and only submitted at this time (later than now, at most 90 days ahead). Pass a timezone-aware datetime; a naive one is read as UTC (``Order.delayed_until`` is naive local time, so call ``.astimezone()`` on it before passing it back).

        Examples:
            ::

                import asyncio
                from decimal import Decimal
                from longbridge.openapi import OAuthBuilder, (
                    AsyncTradeContext,
                    Config,
                    OrderSide,
                    OrderType,
                    TimeInForceType,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.submit_order(
                        symbol="700.HK",
                        order_type=OrderType.LO,
                        side=OrderSide.Buy,
                        submitted_quantity=Decimal(500),
                        time_in_force=TimeInForceType.Day,
                        submitted_price=Decimal(50),
                        remark="Hello from Python SDK",
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def submit_multileg(
        self,
        side: Type[OrderSide],
        order_type: Type[OrderType],
        submitted_quantity: Decimal,
        strategy: Type[MultiLegStrategy],
        legs: List[Tuple[str, Decimal]],
        submitted_price: Optional[Decimal] = None,
        remark: Optional[str] = None,
        client_request_id: Optional[str] = None,
        delayed_until: Optional[datetime] = None,
    ) -> Awaitable[SubmitOrderResponse]:
        """
        Submit a multi-leg option combination order (such as vertical spreads,
        straddles, strangles, collars, etc.). Returns an awaitable that
        resolves to SubmitOrderResponse. Same parameters as sync
        TradeContext.submit_multileg.

        Args:
            side: Order side.
            order_type: Order type.
            submitted_quantity: Submitted quantity (number of combinations).
            strategy: Multi-leg strategy.
            legs: Legs of the combination order, a list of `(symbol, ratio_quantity)` tuples. Each ``ratio_quantity`` must be positive — a leg's direction comes from
                ``strategy`` plus ``side``, not from the sign of the ratio; a negative or
                zero ratio is rejected by the server with ``602001``
            submitted_price: Submitted price (required for limit order types such as `LO`).
            remark: Remark (max 255 characters).
            client_request_id: Idempotent request ID. If not specified, idempotency control is skipped. The server caches this ID for 10 minutes to prevent duplicate orders.
            delayed_until: Time-condition submit time (later than now, at most 90 days ahead; only ``LO`` / ``MO`` support time conditions). Pass a timezone-aware datetime; a naive one is read as UTC (``Order.delayed_until`` is naive local time, so call ``.astimezone()`` on it before passing it back).

        Examples:
            ::

                import asyncio
                from decimal import Decimal
                from longbridge.openapi import (
                    OAuthBuilder,
                    AsyncTradeContext,
                    Config,
                    OrderSide,
                    OrderType,
                    MultiLegStrategy,
                )

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.submit_multileg(
                        side=OrderSide.Buy,
                        order_type=OrderType.LO,
                        submitted_quantity=Decimal(1),
                        strategy=MultiLegStrategy.VerticalCallSpread,
                        submitted_price=Decimal("1.5"),
                        legs=[
                            ("QQQ260731C764000.US", Decimal(1)),
                            ("QQQ260731C767000.US", Decimal(1)),
                        ],
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def cancel_order(self, order_id: str, is_attached: bool = False) -> Awaitable[None]:
        """
        Cancel order by order_id. Returns an awaitable.

        Args:
            order_id: Order ID.
            is_attached: When set together with order_id, indicates that order_id is an attached sub-order ID. The server will look up using the attached order ID instead of treating it as a regular order ID. Has no effect without order_id

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    await ctx.cancel_order("709043056541253632")

                asyncio.run(main())
        """
        ...

    def account_balance(
        self, currency: Optional[str] = None
    ) -> Awaitable[List[AccountBalance]]:
        """
        Get account balance. Optional currency filter. Returns an awaitable that resolves to account balance list.

        AP accounts only: US data-center accounts get a region error; use ``us_cash_and_buy_power`` (or ``us_asset_overview``) instead.

        Args:
            currency: Currency filter.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.account_balance()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def cash_flow(
        self,
        start_at: datetime,
        end_at: datetime,
        business_type: Optional[Type[BalanceType]] = None,
        symbol: Optional[str] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> Awaitable[List[CashFlow]]:
        """
        Get cash flow. Required: start_at, end_at. Optional: business_type, symbol, page, size. Returns an awaitable that resolves to cash flow list.

        AP accounts only: US data-center accounts get a region error; use ``us_transaction_history`` instead.

        Args:
            start_at: Start time.
            end_at: End time.
            business_type: Balance type.
            symbol: Target security code.
            page: Start page (default 1).
            size: Page size (default 50).

        Examples:
            ::

                import asyncio
                import datetime
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.cash_flow(
                        start_at=datetime.datetime(2022, 5, 9),
                        end_at=datetime.datetime(2022, 5, 12),
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def fund_positions(
        self, symbols: Optional[List[str]] = None
    ) -> Awaitable[FundPositionsResponse]:
        """
        Get fund positions. Optional filter: symbols. Returns an awaitable that resolves to fund positions response.

        AP accounts only: US data-center accounts have no fund holdings and get a region error. No US equivalent.

        Args:
            symbols: Filter by fund codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.fund_positions()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def stock_positions(
        self, symbols: Optional[List[str]] = None
    ) -> Awaitable[StockPositionsResponse]:
        """
        Get stock positions. Optional filter: symbols. Returns an awaitable that resolves to stock positions response.

        AP accounts only: US data-center accounts get a region error; use ``us_asset_overview`` (``stock_list``) instead.

        Args:
            symbols: Filter by stock codes.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.stock_positions()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def margin_ratio(self, symbol: str) -> Awaitable[MarginRatio]:
        """
        Get margin ratio for symbol. Returns an awaitable that resolves to margin ratio.

        AP accounts only: US data-center accounts get a region error. No US equivalent; for US margin info see ``us_cash_and_buy_power`` (``margin_status``).

        Args:
            symbol: Security symbol.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.margin_ratio("700.HK")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def risk_assessment(self) -> Awaitable[RiskAssessment]:
        """
        Get the risk assessment (suitability questionnaire) result of the current member. Returns an awaitable that resolves to risk assessment.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.risk_assessment()
                    print(resp)

                asyncio.run(main())
        """
        ...

    def order_detail(self, order_id: str, is_attached: bool = False) -> Awaitable[OrderDetail]:
        """
        Get order detail by order_id. Returns an awaitable that resolves to order detail.

        AP accounts only: US data-center accounts get a region error; use ``us_order_detail`` instead.

        Args:
            order_id: Order ID.
            is_attached: When set together with order_id, indicates that order_id is an attached sub-order ID. The server will look up using the attached order ID instead of treating it as a regular order ID. Has no effect without order_id.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.order_detail("701276261045858304")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def estimate_max_purchase_quantity(
        self,
        symbol: str,
        order_type: Type[OrderType],
        side: Type[OrderSide],
        price: Optional[Decimal] = None,
        currency: Optional[str] = None,
        order_id: Optional[str] = None,
        fractional_shares: bool = False,
    ) -> Awaitable[EstimateMaxPurchaseQuantityResponse]:
        """
        Estimate maximum purchase quantity. Returns an awaitable that resolves to estimate response. order_id required when estimating for replace order.

        Args:
            symbol: Security symbol.
            order_type: Order type.
            side: Order side.
            price: Estimated order price.
            currency: Settlement currency.
            order_id: Order ID (required when estimating for replace order).
            fractional_shares: Get maximum fractional share buying power.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncTradeContext, Config, OrderType, OrderSide

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncTradeContext.create(config)
                    resp = await ctx.estimate_max_purchase_quantity(
                        symbol="700.HK",
                        order_type=OrderType.LO,
                        side=OrderSide.Buy,
                    )
                    print(resp)

                asyncio.run(main())
        """
        ...

    def estimate_multileg_available_quantity(
        self,
        side: Type[OrderSide],
        order_type: Type[OrderType],
        submitted_quantity: Decimal,
        strategy: Type[MultiLegStrategy],
        legs: list[str],
        submitted_price: Optional[Decimal] = None,
    ) -> Awaitable[EstimateMultiLegAvailableQuantityResponse]:
        """
        Estimate a multi-leg option combination's maximum tradable quantity and
        margin impact before submitting the order (US market only). Returns an
        awaitable that resolves to the estimate response.

        Args:
            side: Order side of the combination
            order_type: Order type, ``LO`` or ``MO`` only (other order types are rejected)
            submitted_quantity: Submitted quantity (number of combinations)
            strategy: Multi-leg strategy
            legs: Combination leg symbols (``ticker.region`` format)
            submitted_price: Estimated order price, required for ``LO``; the estimate is currently computed from market prices, so it does not change the result
        """
        ...

    def us_query_orders(
        self,
        symbol: Optional[str] = None,
        action: int = 0,
        start_at: int = 0,
        end_at: int = 0,
        query_type: int = 0,
        page: int = 1,
        limit: int = 20,
    ) -> "Awaitable[str]":
        """Query US order list (paginated). Returns awaitable JSON string. US token required.

        Args:
            symbol: Optional symbol filter, e.g. ``"AAPL.US"``
            action: Direction filter: 0=all, 1=buy, 2=sell
            start_at: Start timestamp (unix seconds); 0 = last 90 days
            end_at: End timestamp (unix seconds); 0 = now
            query_type: 0=all (incl. Rejected), 1=pending, 2=history (filled only)
            page: Page number, 1-based
            limit: Page size

        Returns:
            Awaitable resolving to JSON string with order list
        """
        ...

    def us_order_detail(self, order_id: str) -> "Awaitable[USOrderDetailResponse]":
        """Get US order detail (async). US token required.

        Args:
            order_id: Order ID

        Returns:
            Awaitable[:class:`USOrderDetailResponse`]
        """
        ...

    def us_asset_overview(self) -> "Awaitable[USAssetOverview]":
        """Get US account asset overview. US token required. Returns awaitable.

        Returns:
            Awaitable resolving to :class:`USAssetOverview`
        """
        ...

    def us_realized_pl(self, currency: str, category: Optional[str] = None) -> "Awaitable[USRealizedPL]":
        """Get realized P&L for the US account. US token required. Returns awaitable.

        Args:
            currency: Currency (e.g. ``"USD"``)
            category: Asset category filter: ``"ALL"``, ``"STOCK"``,
                ``"OPTION"``, or ``"CRYPTO"``; ``None`` for all

        Returns:
            Awaitable resolving to :class:`USRealizedPL`
        """
        ...

    def us_cash_and_buy_power(self, currency: Optional[str] = None) -> "Awaitable[USCashAndBuyPower]":
        """Get cash, buying power and margin status for the US account. US token required. Returns awaitable.

        Args:
            currency: Currency (e.g. ``"USD"``); ``None`` for the server default

        Returns:
            Awaitable resolving to :class:`USCashAndBuyPower`
        """
        ...

    def us_available_holding(
        self,
        symbol: str,
        equity_type: Optional[str] = None,
        position_side: Optional[str] = None,
    ) -> "Awaitable[USAvailableHolding]":
        """Get the quantity of a US holding that is available to trade. US token required. Returns awaitable.

        Args:
            symbol: Security symbol, e.g. ``"AAPL.US"``, an option symbol such as
                ``"AAPL261120C345000.US"``, or a crypto pair such as ``"BTCUSD.BKKT"``
            equity_type: ``"STOCK"`` (default), ``"OPTION"`` or ``"CRYPTO"``
            position_side: ``"LONG"`` (default) or ``"SHORT"``

        Returns:
            Awaitable resolving to :class:`USAvailableHolding`
        """
        ...

    def us_transaction_history(
        self,
        start_at: datetime,
        end_at: datetime,
        page: int = 1,
        size: int = 20,
        types: Optional[List[str]] = None,
        currency: Optional[str] = None,
    ) -> "Awaitable[USTransactionHistory]":
        """Get the US account transaction history, one page at a time. US token required. Returns awaitable.

        Args:
            start_at: Start time (inclusive)
            end_at: End time (inclusive)
            page: Page number, starting at 1
            size: Page size
            types: Transaction types to include; ``None`` for all. Values:
                ``"TT_DEPOSIT_AND_WITHDRAWAL"``, ``"TT_STOCKS_AND_ETFS_TRADING"``,
                ``"TT_OPTIONS_TRADING"``, ``"TT_CRYPTO_TRADING"``,
                ``"TT_CORPORATE_ACTION"``, ``"TT_TRANSFER_IN_AND_OUT"``,
                ``"TT_CRYPTO_TRANSFER"``, ``"TT_MARGIN_FINANCING"``, ``"TT_OTHER"``
            currency: Currency filter (e.g. ``"USD"``); ``None`` for all

        Returns:
            Awaitable resolving to :class:`USTransactionHistory`
        """
        ...

    def us_exchange_rates(self) -> "Awaitable[USExchangeRates]":
        """Get the exchange rates used by the US account. US token required. Returns awaitable.

        Returns:
            Awaitable resolving to :class:`USExchangeRates`
        """
        ...

    async def set_on_grid_order_changed(self, callback: Callable[["PushGridOrderChanged"], None]) -> None:
        """Set the grid-order-changed push callback."""
        ...

class StatementType:
    """
    Statement type
    """

    class Daily(StatementType):
        """
        Daily statement
        """

    class Monthly(StatementType):
        """
        Monthly statement
        """

class StatementItem:
    """
    Statement item
    """

    dt: int
    """
    Statement date (integer, e.g. 20250301)
    """

    file_key: str
    """
    File key used to request the download URL
    """

class GetStatementListResponse:
    """
    Response for get statement list
    """

    list: List[StatementItem]
    """
    List of statement items
    """

class GetStatementResponse:
    """
    Response for get statement download URL
    """

    url: str
    """
    Presigned download URL
    """

class BankCardStatus:
    """
    Verification status of a bank card

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(BankCardStatus):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Unverified(BankCardStatus):
        """
        Not verified (server code 0)
        """

        ...

    class UnderReview(BankCardStatus):
        """
        Under review (server code 1)
        """

        ...

    class Verified(BankCardStatus):
        """
        Verified (server code 2)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class BankCardWitnessState:
    """
    Witness (in-person / video verification) state of a bank card

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(BankCardWitnessState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class NotRequired(BankCardWitnessState):
        """
        Witnessing not required (server code 1)
        """

        ...

    class Pending(BankCardWitnessState):
        """
        Witnessing pending (server code 2)
        """

        ...

    class Witnessed(BankCardWitnessState):
        """
        Witnessed (server code 3)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class BankCardBindState:
    """
    Binding state of a bank card

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(BankCardBindState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Binding(BankCardBindState):
        """
        Binding in progress (server code 0)
        """

        ...

    class Bound(BankCardBindState):
        """
        Bound (server code 1)
        """

        ...

    class Failed(BankCardBindState):
        """
        Binding failed (server code 2)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class AuthorizationStatus:
    """
    Status of a bank-card authorization (eDDA, bank securities account, FPS) or of
    an eDDA application

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(AuthorizationStatus):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Unauthorized(AuthorizationStatus):
        """
        Not authorized (server code 0)
        """

        ...

    class Authorized(AuthorizationStatus):
        """
        Authorized (server code 1)
        """

        ...

    class Authorizing(AuthorizationStatus):
        """
        Authorization in progress (server code 2)
        """

        ...

    class Failed(AuthorizationStatus):
        """
        Authorization failed (see the message field for the reason) (server code 3)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class StockTransferInState:
    """
    State of a stock transfer-in application (another broker to this account)

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(StockTransferInState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Submitted(StockTransferInState):
        """
        Submitted (server code 0)
        """

        ...

    class Cancelled(StockTransferInState):
        """
        Cancelled (server code 1)
        """

        ...

    class Completed(StockTransferInState):
        """
        Completed (server code 3)
        """

        ...

    class Processing(StockTransferInState):
        """
        Processing (server code 5)
        """

        ...

    class PartiallyCompleted(StockTransferInState):
        """
        Partially completed (server code 7)
        """

        ...

    class Failed(StockTransferInState):
        """
        Failed (server code 8)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class StockTransferOutState:
    """
    State of a stock transfer-out application (this account to another broker)

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(StockTransferOutState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Submitted(StockTransferOutState):
        """
        Submitted (the only state in which the application can still be cancelled) (server code 0)
        """

        ...

    class Processing(StockTransferOutState):
        """
        Processing (server code 1)
        """

        ...

    class Executing(StockTransferOutState):
        """
        Executing (server code 2)
        """

        ...

    class Completed(StockTransferOutState):
        """
        Completed (server code 3)
        """

        ...

    class Cancelled(StockTransferOutState):
        """
        Cancelled (server code 4)
        """

        ...

    class PartiallyCompleted(StockTransferOutState):
        """
        Partially completed (server code 5)
        """

        ...

    class Failed(StockTransferOutState):
        """
        Failed (server code 6)
        """

        ...

    class Rejected(StockTransferOutState):
        """
        Rejected (server code 7)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class TransferStockState:
    """
    State of one stock inside a stock transfer application

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(TransferStockState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Processing(TransferStockState):
        """
        Processing (server code 0)
        """

        ...

    class Succeeded(TransferStockState):
        """
        Succeeded (server code 1)
        """

        ...

    class Failed(TransferStockState):
        """
        Failed (server code 2)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class RewardType:
    """
    Type of a reward record

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(RewardType):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Cash(RewardType):
        """
        Cash reward (server code 0)
        """

        ...

    class Gift(RewardType):
        """
        Gift (prize) (server code 1)
        """

        ...

    class Coupon(RewardType):
        """
        Coupon (server code 2)
        """

        ...

    class Task(RewardType):
        """
        Task reward (server code 3)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class RewardDetailKind:
    """
    Which upstream detail object a reward record came from
    """

    class None_(RewardDetailKind):
        """
        No known detail object (e.g. a task reward); only the reward type is
        set
        """

        ...

    class Cash(RewardDetailKind):
        """
        The `cash` object
        """

        ...

    class Card(RewardDetailKind):
        """
        The `card` (coupon) object
        """

        ...

    class Prize(RewardDetailKind):
        """
        The `prize` (gift) object
        """

        ...

class RewardStatus:
    """
    Status of a reward record

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(RewardStatus):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Upcoming(RewardStatus):
        """
        Upcoming (server code 0)
        """

        ...

    class Cancelled(RewardStatus):
        """
        Cancelled (server code 1)
        """

        ...

    class ExitedActivity(RewardStatus):
        """
        The user exited the activity (server code 2)
        """

        ...

    class Unclaimed(RewardStatus):
        """
        Not claimed yet (server code 8)
        """

        ...

    class Issuing(RewardStatus):
        """
        Being issued (server code 10)
        """

        ...

    class Issued(RewardStatus):
        """
        Issued (server code 12)
        """

        ...

    class Failed(RewardStatus):
        """
        Issuing failed (server code 13)
        """

        ...

    class Exchanged(RewardStatus):
        """
        Exchanged (server code 16)
        """

        ...

    class Expired(RewardStatus):
        """
        Expired (server code 17)
        """

        ...

    class Refunded(RewardStatus):
        """
        Refunded (server code 18)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class RewardDeliverStatus:
    """
    Delivery status of an issued prize (only meaningful for issued gift rewards)

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(RewardDeliverStatus):
        """
        Unknown: an undocumented code, or no delivery status (never sent to the
        server)
        """

        ...

    class NotActivated(RewardDeliverStatus):
        """
        Not activated (server code 0)
        """

        ...

    class ActivatedOrShipping(RewardDeliverStatus):
        """
        Activated, or shipping (server code 1)
        """

        ...

    class Consumed(RewardDeliverStatus):
        """
        Consumed (server code 2)
        """

        ...

    class EVoucherActivating(RewardDeliverStatus):
        """
        E-voucher activating (server code 5)
        """

        ...

    class EVoucherExpired(RewardDeliverStatus):
        """
        E-voucher expired before activation (server code 6)
        """

        ...

    class EVoucherInvalid(RewardDeliverStatus):
        """
        E-voucher invalid (server code 7)
        """

        ...

    class AddressMissing(RewardDeliverStatus):
        """
        Shipping address missing (server code 8)
        """

        ...

    class AddressFilled(RewardDeliverStatus):
        """
        Shipping address filled (server code 9)
        """

        ...

    class Shipping(RewardDeliverStatus):
        """
        Shipping (server code 10)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class CouponTargetType:
    """
    Instrument type a coupon applies to

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(CouponTargetType):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Stock(CouponTargetType):
        """
        Stocks (server code 0, `StockTrade`)
        """

        ...

    class UsOption(CouponTargetType):
        """
        US stock options (server code 1, `UsStockOptions`)
        """

        ...

    class HkWarrant(CouponTargetType):
        """
        HK warrants (server code 2, `HkStockWarrant`)
        """

        ...

    class Etf(CouponTargetType):
        """
        ETF (server code 3)
        """

        ...

    class Lof(CouponTargetType):
        """
        LOF (server code 4)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class IpoCouponTargetType:
    """
    IPO subscription type an IPO commission coupon applies to

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(IpoCouponTargetType):
        """
        Unknown: unset or an undocumented code (never sent to the server)
        """

        ...

    class Financing(IpoCouponTargetType):
        """
        Financing (margin) IPO subscription (server code 1, `FinancingIPO`)
        """

        ...

    class Cash(IpoCouponTargetType):
        """
        Cash IPO subscription (server code 2, `CashIPO`)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class CommissionUnlimitedType:
    """
    Kind of commission coupon (the server's `unlimited` code). The meanings are the ones the Longbridge app gives the codes; the proto names are given in brackets.

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(CommissionUnlimitedType):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Proportionate(CommissionUnlimitedType):
        """
        Time-limited free commission (`Proportionate`, server code 0)
        """

        ...

    class Full(CommissionUnlimitedType):
        """
        Commission rebate (`Full`, server code 1)
        """

        ...

    class Lifetime(CommissionUnlimitedType):
        """
        Commission deduction (`Lifetime`, server code 2)
        """

        ...

    class ByAmountPer(CommissionUnlimitedType):
        """
        Per-use card with a fixed amount per use: `amount / usage_count` (`ByAmountPer`, server code 6)
        """

        ...

    class ByRatePer(CommissionUnlimitedType):
        """
        Per-use discount card, capped at `amount_limit` per use (`ByRatePer`, server code 7)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class QuoteInvestorType:
    """
    Investor type a quote coupon applies to

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(QuoteInvestorType):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Any(QuoteInvestorType):
        """
        Any investor (server code 0, `INVESTOR_TYPE_ANY`)
        """

        ...

    class NonProfessional(QuoteInvestorType):
        """
        Non-professional investors (server code 1,
        `INVESTOR_TYPE_NON_PROFESSIONAL`)
        """

        ...

    class Professional(QuoteInvestorType):
        """
        Professional investors (server code 2, `INVESTOR_TYPE_PROFESSIONAL`)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class CouponStatus:
    """
    Status of a coupon

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(CouponStatus):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Unused(CouponStatus):
        """
        Unused (server code 0)
        """

        ...

    class Used(CouponStatus):
        """
        Used (server code 1)
        """

        ...

    class Expired(CouponStatus):
        """
        Expired (server code 2)
        """

        ...

    class Redeeming(CouponStatus):
        """
        Being redeemed (server code 3)
        """

        ...

    class InUse(CouponStatus):
        """
        In use (server code 4)
        """

        ...

    class Processing(CouponStatus):
        """
        Processing (server code 5)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class DepositState:
    """
    State of a deposit record

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(DepositState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Processing(DepositState):
        """
        Processing (server code 0)
        """

        ...

    class Credited(DepositState):
        """
        Credited to the account (server code 1)
        """

        ...

    class Failed(DepositState):
        """
        Failed (server code 2)
        """

        ...

    class Cancelled(DepositState):
        """
        Cancelled (server code 3)
        """

        ...

    class Invalidated(DepositState):
        """
        Invalidated (server code 4)
        """

        ...

    class Rejected(DepositState):
        """
        Rejected (server code 5)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class WithdrawalState:
    """
    State of a withdrawal record

    The enum's own integer value is not the server code: use ``code`` to
    get the code the server uses.
    """

    class Unknown(WithdrawalState):
        """
        Unknown: an undocumented code (never sent to the server)
        """

        ...

    class Submitted(WithdrawalState):
        """
        Submitted (server code 0)
        """

        ...

    class Processing(WithdrawalState):
        """
        Processing (server code 1)
        """

        ...

    class Rejected(WithdrawalState):
        """
        Rejected (server code 2)
        """

        ...

    class Cancelled(WithdrawalState):
        """
        Cancelled (server code 3)
        """

        ...

    class Remitted(WithdrawalState):
        """
        Remitted (server code 4)
        """

        ...

    class Failed(WithdrawalState):
        """
        Failed (server code 5)
        """

        ...

    class Refunded(WithdrawalState):
        """
        Refunded (server code 6)
        """

        ...

    class ApprovedAwaitingPayout(WithdrawalState):
        """
        Approved, awaiting payout (server code 7)
        """

        ...

    class LargeAmountReview(WithdrawalState):
        """
        Large-amount review (server code 8)
        """

        ...

    class ChangePendingApproval(WithdrawalState):
        """
        Change pending approval (server code 9)
        """

        ...

    class DeletionPendingApproval(WithdrawalState):
        """
        Deletion pending approval (server code 10)
        """

        ...

    class Deleted(WithdrawalState):
        """
        Deleted (server code 11)
        """

        ...

    class RejectionPendingApproval(WithdrawalState):
        """
        Rejection pending approval (server code 12)
        """

        ...

    class AwaitingConfirmation(WithdrawalState):
        """
        Awaiting confirmation (server code 15)
        """

        ...

    @property
    def code(self) -> int:
        """
        The server code of this value (``-1`` for ``Unknown``, which is not a
        server code)
        """
        ...

class CouponOrderType:
    """
    Which orders of a coupon to list
    """

    class Locked(CouponOrderType):
        """
        Orders the coupon is locked to (in progress)
        """

        ...

    class Settled(CouponOrderType):
        """
        Orders whose rebate has been settled
        """

        ...

class BankCardAuthorization:
    """
    An authorization attached to a bank card (eDDA, bank securities account, FPS,
    ...)
    """

    flow_id: str
    """
    Authorization flow: `hk_edda` / `hk_sdda` (eDDA), `hk_bank_sec`, `hk_fps`, ...
    """

    name: str
    """
    Display name of the authorization
    """

    currency: str
    """
    Authorized currency
    """

    status: Type[AuthorizationStatus]
    """
    Authorization status
    """

    status_raw: Optional[int]
    """
    The server's numeric code of `status`, also when it is a code
    this SDK does not know (`status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    message: str
    """
    Failure reason (empty unless the authorization failed)
    """

    is_support: bool
    """
    Whether this authorization is supported for the card
    """

    max_amount: Optional[Decimal]
    """
    Maximum amount per debit (none when not set)
    """

    max_amount_unlimited: bool
    """
    Whether the per-debit amount is unlimited
    """

    daily_max_count: Optional[int]
    """
    Maximum number of debits per day (none when not set)
    """

    daily_max_count_unlimited: bool
    """
    Whether the daily debit count is unlimited
    """

    expiry_date: Optional[datetime]
    """
    Expiry date of the authorization (none when not set, and for a long-term
    authorization: the server's 9999-12-31 "never expires" sentinel, like any
    date in or after 2100, is none; check ``long_term_valid``)
    """

    long_term_valid: bool
    """
    Whether the authorization never expires
    """

    doc_reviewing: bool
    """
    Whether submitted documents are under review
    """

    no_prior_deposit_reviewing: bool
    """
    Whether the "no prior deposit" check is under review
    """

class BankCard:
    """
    A linked bank card
    """

    id: str
    """
    Bank card ID (pass to edda_applications)
    """

    bank_id: str
    """
    Bank ID
    """

    bank: str
    """
    Bank name
    """

    bank_en: str
    """
    Bank name in English
    """

    bank_code: str
    """
    Bank code
    """

    account: str
    """
    Bank account number, as returned by the server (not masked)
    """

    account_type: str
    """
    Account type
    """

    country: str
    """
    Country or region of the bank (e.g. `Hong Kong`; not a currency)
    """

    country_display: str
    """
    Country or region as displayed in the app, as returned by the server
    """

    region: str
    """
    Region code
    """

    region_name: str
    """
    Region name
    """

    swift_code: str
    """
    SWIFT code
    """

    remark: str
    """
    Remark
    """

    status: Type[BankCardStatus]
    """
    Verification status
    """

    status_raw: Optional[int]
    """
    The server's numeric code of `status`, also when it is a code
    this SDK does not know (`status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    witness_state: Type[BankCardWitnessState]
    """
    Witness state
    """

    witness_state_raw: Optional[int]
    """
    The server's numeric code of `witness_state`, also when it is a code
    this SDK does not know (`witness_state` is then `Unknown`); none when the
    value is missing or is not a code
    """

    support_witness: bool
    """
    Whether the card supports witnessing
    """

    bind_state: Type[BankCardBindState]
    """
    Binding state
    """

    bind_state_raw: Optional[int]
    """
    The server's numeric code of `bind_state`, also when it is a code
    this SDK does not know (`bind_state` is then `Unknown`); none when the
    value is missing or is not a code
    """

    bind_tip: str
    """
    Binding hint text
    """

    bind_fail_reason: str
    """
    Why binding the card failed (empty unless binding failed)
    """

    withdraw_fee: str
    """
    Withdrawal fee text, as returned by the server
    """

    created_at: Optional[datetime]
    """
    Time the card was added
    """

    auth_list: List[BankCardAuthorization]
    """
    Authorizations attached to the card
    """

class EddaApplication:
    """
    An eDDA authorization application of a bank card
    """

    id: str
    """
    Application ID
    """

    flow_id: str
    """
    Authorization flow: `hk_edda` (authorized at the bank) or `hk_sdda` (authorized in the app)
    """

    name: str
    """
    Display name of the authorization
    """

    currency: str
    """
    Authorized currency
    """

    status: Type[AuthorizationStatus]
    """
    Application status
    """

    status_raw: Optional[int]
    """
    The server's numeric code of `status`, also when it is a code
    this SDK does not know (`status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    message: str
    """
    Failure reason (empty unless the application failed)
    """

    created_at: Optional[datetime]
    """
    Time the application was filed
    """

    updated_at: Optional[datetime]
    """
    Time the application was last updated
    """

class TransferStock:
    """
    One stock in a stock transfer application
    """

    code: str
    """
    Stock code
    """

    name: str
    """
    Stock name
    """

    name_en: str
    """
    Stock name in English
    """

    market: str
    """
    Market
    """

    counter_id: str
    """
    Counter ID
    """

    amount: Optional[Decimal]
    """
    Quantity
    """

    currency: str
    """
    Currency
    """

    cost: Optional[Decimal]
    """
    Cost price
    """

    state_code: Type[TransferStockState]
    """
    State code of this stock in the transfer
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of `state_code`, also when it is a code
    this SDK does not know (`state_code` is then `Unknown`); none when the
    value is missing or is not a code
    """

    street_amount: Optional[Decimal]
    """
    Quantity held in street name, as returned by the server
    """

    nominee_amount: Optional[Decimal]
    """
    Quantity held by a nominee, as returned by the server
    """

    own_amount: Optional[Decimal]
    """
    Quantity held in the holder's own name, as returned by the server
    """

    certificate_count: int
    """
    Number of share certificates, as returned by the server
    """

    position_side: str
    """
    Position side
    """

class StockTransferIn:
    """
    A stock transfer-in application (another broker to this account)
    """

    id: str
    """
    Record ID
    """

    order_id: str
    """
    Order ID
    """

    market: str
    """
    Market
    """

    broker: str
    """
    Name of the other broker
    """

    broker_id: str
    """
    ID of the other broker
    """

    broker_en: str
    """
    English name of the other broker
    """

    broker_code: str
    """
    Broker code of the other broker
    """

    account: str
    """
    Account number at the other broker, as returned by the server (not masked)
    """

    state: str
    """
    State text, as returned by the server
    """

    state_code: Type[StockTransferInState]
    """
    State code
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of `state_code`, also when it is a code
    this SDK does not know (`state_code` is then `Unknown`); none when the
    value is missing or is not a code
    """

    app_state: str
    """
    App-side state: `noticed` means the user tapped "I have notified the broker" in
    the app (the user's own confirmation, not a Longbridge action); `default`
    otherwise
    """

    can_modify: bool
    """
    Whether the application can still be cancelled or changed
    """

    created_at: Optional[datetime]
    """
    Created time
    """

    updated_at: Optional[datetime]
    """
    Updated time
    """

    process_at: Optional[datetime]
    """
    Processing start time (none when not set)
    """

    exec_at: Optional[datetime]
    """
    Execution time (none when not executed)
    """

    agree_at: Optional[datetime]
    """
    Time the other broker agreed (none when not set)
    """

    refuse_at: Optional[datetime]
    """
    Time the application was refused (none when not set)
    """

    cancel_at: Optional[datetime]
    """
    Time the application was cancelled (none when not set)
    """

    remark: str
    """
    Remark
    """

    reason: str
    """
    Reason (e.g. for a failure)
    """

    stocks: List[TransferStock]
    """
    Stocks in the application
    """

class StockTransferInResponse:
    """
    Response for the stock transfer-in list
    """

    records: List[StockTransferIn]
    """
    Records
    """

    total: int
    """
    Total number of records
    """

class StockTransferOut:
    """
    A stock transfer-out application (this account to another broker)
    """

    id: str
    """
    Record ID
    """

    order_id: str
    """
    Order ID
    """

    market: str
    """
    Market
    """

    broker: str
    """
    Name of the other broker
    """

    broker_id: str
    """
    ID of the other broker
    """

    broker_en: str
    """
    English name of the other broker
    """

    broker_code: str
    """
    Broker code of the other broker
    """

    account: str
    """
    Account number at the other broker, as returned by the server (not masked)
    """

    state: str
    """
    State text, as returned by the server
    """

    state_code: Type[StockTransferOutState]
    """
    State code. Only `Submitted` applications can be cancelled
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of `state_code`, also when it is a code
    this SDK does not know (`state_code` is then `Unknown`); none when the
    value is missing or is not a code
    """

    app_state: str
    """
    App-side state: ``noticed`` means the user tapped "I have notified the
    broker" in the app (the user's own confirmation, not a Longbridge action);
    ``default`` otherwise
    """

    created_at: Optional[datetime]
    """
    Created time
    """

    updated_at: Optional[datetime]
    """
    Updated time
    """

    process_at: Optional[datetime]
    """
    Processing start time (none when not set)
    """

    exec_at: Optional[datetime]
    """
    Execution time (none when not executed)
    """

    agree_at: Optional[datetime]
    """
    Time the other broker agreed (none when not set)
    """

    refuse_at: Optional[datetime]
    """
    Time the application was refused (none when not set)
    """

    cancel_at: Optional[datetime]
    """
    Time the application was cancelled (none when not set)
    """

    remark: str
    """
    Remark
    """

    reason: str
    """
    Reason (e.g. for a rejection)
    """

    stocks: List[TransferStock]
    """
    Stocks in the application
    """

class RewardRecord:
    """
    A reward record from the reward center (prize redemption secrets `coupon_secret`, cash card codes `cash_card_code` and shipping contacts are not modelled)
    """

    reward_type: Type[RewardType]
    """
    Reward type: named after the first detail object the server sent (`cash`, `card`, `prize`, in that order), else the server's `reward_type` code
    """

    reward_type_raw: Optional[int]
    """
    The server's numeric code of `reward_type`, also when it is a code
    this SDK does not know (`reward_type` is then `Unknown`); none when the
    value is missing or is not a code
    """

    detail_kind: Type[RewardDetailKind]
    """
    The detail object the fields below came from
    """

    record_id: str
    """
    Record ID
    """

    activity_title: str
    """
    Title of the activity that granted the reward
    """

    title: str
    """
    Reward title
    """

    description: str
    """
    Reward description
    """

    card_type: str
    """
    Coupon type (coupon rewards), e.g. `commission`
    """

    card_status: Type[CouponStatus]
    """
    Coupon status (coupon rewards; ``CouponStatus.Unknown`` otherwise)
    """

    card_status_raw: Optional[int]
    """
    The server's numeric code of `card_status`, also when it is a code
    this SDK does not know (`card_status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    prize_type: Optional[int]
    """
    Prize type code (gift rewards; `0` = physical goods), none when not set
    """

    amount: Optional[Decimal]
    """
    Amount
    """

    currency: str
    """
    Currency
    """

    status: Type[RewardStatus]
    """
    Reward status
    """

    status_raw: Optional[int]
    """
    The server's numeric code of `status`, also when it is a code
    this SDK does not know (`status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    deliver_status: Type[RewardDeliverStatus]
    """
    Delivery status (issued gift rewards only)
    """

    deliver_status_raw: Optional[int]
    """
    The server's numeric code of `deliver_status` (e.g. 11 where `deliver_status` reads `AddressFilled`), also when it is a code
    this SDK does not know (`deliver_status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    exit_status: int
    """
    Exit status code, as returned by the server
    """

    send_time: Optional[datetime]
    """
    Time the reward was sent
    """

    start_time: Optional[datetime]
    """
    Start time
    """

    end_time: Optional[datetime]
    """
    End time
    """

    effective_time: Optional[datetime]
    """
    Effective time
    """

    receive_deadline: Optional[datetime]
    """
    Deadline to claim the reward
    """

class RewardRecordsResponse:
    """
    Response for the reward record list
    """

    list: List[RewardRecord]
    """
    Reward records
    """

    total: int
    """
    Total number of records
    """

class CouponCommission:
    """
    Commission terms of a commission coupon (`commission`)
    """

    markets: List[str]
    """
    Markets the coupon applies to
    """

    rebate_rate: str
    """
    Rebate rate, as returned by the server
    """

    bz_types: List[Type[CouponTargetType]]
    """
    Instrument types the coupon applies to
    """

    bz_types_raw: List[int]
    """
    The server's numeric codes of `bz_types`, including codes this
    SDK does not know (`Unknown` in `bz_types`); always the same
    length and order as `bz_types`: elements that are neither a code
    nor a known name are left out of both
    """

    commission_balance: Optional[Decimal]
    """
    Remaining commission balance
    """

    commission_duration: int
    """
    Commission duration in seconds (the app reads 200 years or more as lifetime free commission)
    """

    unlimited: Type[CommissionUnlimitedType]
    """
    Kind of commission coupon (the server's `unlimited` code)
    """

    unlimited_raw: Optional[int]
    """
    The server's numeric code of `unlimited`, also when it is a code
    this SDK does not know (`unlimited` is then `Unknown`); none when the
    value is missing or is not a code
    """

    commission_expired_time: Optional[datetime]
    """
    Commission expiry time (none when not set)
    """

    usage_count: int
    """
    Number of times used
    """

    lave_usage_count: int
    """
    Number of uses left
    """

    settlement_model: str
    """
    Settlement model, as returned by the server
    """

    amount_limit: int
    """
    Amount cap per use of a per-use discount card (`ByRatePer`), as returned by the server
    """

    superposition: bool
    """
    Whether the coupon can be combined with other coupons
    """

class CouponAiBenefit:
    """
    Terms of an AI benefit coupon (`ai_benefit`)
    """

    benefit_days: int
    """
    Length of the benefit in days
    """

    benefit_start: Optional[datetime]
    """
    Start of the benefit (none when not set)
    """

    benefit_end: Optional[datetime]
    """
    End of the benefit (none when not set)
    """

    benefit_tag: str
    """
    Benefit tag, as returned by the server
    """

class CouponCash:
    """
    Terms of a cash coupon (`cash`)
    """

    receive_duration: int
    """
    Receive duration, as returned by the server (its unit and meaning are not confirmed)
    """

class CouponCoffeeStore:
    """
    A store of a coffee coupon
    """

    store_id: int
    """
    Store ID
    """

    store_name: str
    """
    Store name
    """

class CouponCoffee:
    """
    Terms of a coffee coupon (`coffee_coupon`)
    """

    coupon_channel: str
    """
    Coupon channel, as returned by the server
    """

    coupon_id: str
    """
    Coupon ID, as returned by the server
    """

    coupon_no: str
    """
    Voucher template code, e.g. `coffee-50` (not a personal redemption code)
    """

    is_available_all_store: bool
    """
    Whether the coupon can be used at every store
    """

    period_type: str
    """
    Period type (e.g. `day`), as returned by the server
    """

    settled_store_id: int
    """
    ID of the store the coupon was settled at (`0` when not settled)
    """

    store_id_list: List[int]
    """
    IDs of the stores the coupon can be used at
    """

    store_list: List[CouponCoffeeStore]
    """
    Stores the coupon can be used at
    """

    threshold: int
    """
    Threshold, as returned by the server
    """

    use_limit: str
    """
    Use limit (`total` or `period`), as returned by the server
    """

class CouponCryptoCounter:
    """
    A counter (security) of a crypto coupon
    """

    counter_id: str
    """
    Counter ID
    """

class CouponCryptoFallback:
    """
    Fallback of a crypto coupon
    """

    enabled: bool
    """
    Whether the fallback is enabled
    """

    counter_id: str
    """
    Counter ID
    """

class CouponCrypto:
    """
    Terms of a crypto coupon (`crypto`)
    """

    fallback: CouponCryptoFallback
    """
    Fallback
    """

    optional_counters: List[CouponCryptoCounter]
    """
    Optional counters
    """

class CouponFinanceInterest:
    """
    Terms of a finance interest coupon (`finance_interest`). The meaning of these fields is not confirmed; they are returned as the server sends them.
    """

    discount_mode: int
    """
    Discount mode, as returned by the server
    """

    discount_rate: Optional[Decimal]
    """
    Discount rate
    """

    superposition: bool
    """
    Whether the coupon can be combined with other coupons
    """

class CouponFundDeduct:
    """
    Terms of a fund deduction coupon (`fund_deduct`)
    """

    max_risk_level: int
    """
    Maximum risk level, as returned by the server
    """

    min_order_amount: str
    """
    Minimum order amount, as returned by the server
    """

    order_types: List[str]
    """
    Order types, as returned by the server
    """

    underlying_type: str
    """
    Underlying type, as returned by the server
    """

    underlying_values: List[str]
    """
    Underlying values, as returned by the server
    """

    underlying_names: List[str]
    """
    Underlying names, as returned by the server
    """

class CouponQuote:
    """
    Terms of a quote (market data) or fundamental-data coupon (`quote` /
    `fundamental`)
    """

    current_end_time: Optional[datetime]
    """
    Current end time (none when not set)
    """

    inapplicable: bool
    """
    Whether the coupon is inapplicable, as returned by the server
    """

    investor_type: Type[QuoteInvestorType]
    """
    Investor type the coupon applies to
    """

    investor_type_raw: Optional[int]
    """
    The server's numeric code of `investor_type`, also when it is a code
    this SDK does not know (`investor_type` is then `Unknown`); none when the
    value is missing or is not a code
    """

    manual_activate: bool
    """
    Whether the coupon is activated manually
    """

    markets: List[str]
    """
    Markets
    """

    member_investor_type: int
    """
    Investor type of the member, as returned by the server
    """

    pair_spu_no: str
    """
    Paired SPU number, as returned by the server
    """

    quote_duration: int
    """
    Quote duration in seconds (the app reads 200 years or more as lifetime)
    """

    quote_market: str
    """
    Quote market
    """

    quote_tags: List[str]
    """
    Quote tags
    """

    superposition: bool
    """
    Whether the coupon can be combined with other coupons
    """

class CouponIpo:
    """
    Terms of an IPO coupon (`ipo`)
    """

    subscription_id: str
    """
    Subscription ID
    """

class CouponIpoCommission:
    """
    Terms of an IPO commission coupon (`ipo_commission`)
    """

    bz_types: List[Type[IpoCouponTargetType]]
    """
    IPO subscription types the coupon applies to
    """

    bz_types_raw: List[int]
    """
    The server's numeric codes of `bz_types`, including codes this
    SDK does not know (`Unknown` in `bz_types`); always the same
    length and order as `bz_types`: elements that are neither a code
    nor a known name are left out of both
    """

    counter_id: str
    """
    Counter ID
    """

    counter_name: str
    """
    Counter name
    """

    financing_limit: str
    """
    Financing limit, as returned by the server
    """

class CouponIpoInterest:
    """
    Terms of an IPO interest coupon (`ipo_interest`)
    """

    discount_rate: str
    """
    Annual interest discount rate, as returned by the server (the app computes the daily discount as rate × financed amount / 365)
    """

class CouponPlatformFeeDeduct:
    """
    Terms of a platform fee deduction coupon (`platform_fee_deduct`)
    """

    bz_types: List[Type[CouponTargetType]]
    """
    Instrument types the coupon applies to
    """

    bz_types_raw: List[int]
    """
    The server's numeric codes of `bz_types`, including codes this
    SDK does not know (`Unknown` in `bz_types`); always the same
    length and order as `bz_types`: elements that are neither a code
    nor a known name are left out of both
    """

    counter_id: str
    """
    Counter ID
    """

    counter_name: str
    """
    Counter name
    """

    markets: List[str]
    """
    Markets the coupon applies to
    """

    usage_count: int
    """
    Number of times used
    """

    lave_usage_count: int
    """
    Number of uses left
    """

    superposition: bool
    """
    Whether the coupon can be combined with other coupons
    """

class CouponStockCounter:
    """
    An optional counter of a stock coupon
    """

    counter_id: str
    """
    Counter ID
    """

    shares: str
    """
    Shares, as returned by the server
    """

class CouponStockFallback:
    """
    Fallback of a stock coupon
    """

    enabled: bool
    """
    Whether the fallback is enabled
    """

    fallback_type: str
    """
    Fallback type (the server's `type`), as returned by the server
    """

    counter_id: str
    """
    Counter ID
    """

    shares: str
    """
    Shares, as returned by the server
    """

class CouponStock:
    """
    Terms of a stock coupon (`stock`)
    """

    counter_id: str
    """
    Counter ID
    """

    counter_name: str
    """
    Counter name
    """

    amount: Optional[Decimal]
    """
    Amount
    """

    redemption_type: str
    """
    Redemption type (`by_card_value` or `shares_number`), as returned by the
    server
    """

    send_way: str
    """
    Delivery way (`card_exchange` or `account_transfer`), as returned by the
    server
    """

    optional_counters: List[CouponStockCounter]
    """
    Optional counters
    """

    fallback: CouponStockFallback
    """
    Fallback
    """

class CouponStockFragment:
    """
    Terms of a stock fragment coupon (`stock_fragment`)
    """

    counter_id: str
    """
    Counter ID
    """

    counter_name: str
    """
    Counter name
    """

    market: str
    """
    Market
    """

    markets: List[str]
    """
    Markets
    """

    underlying_type: Type[CouponTargetType]
    """
    Instrument type the coupon applies to
    """

    underlying_type_raw: Optional[int]
    """
    The server's numeric code of `underlying_type`, also when it is a code
    this SDK does not know (`underlying_type` is then `Unknown`); none when the
    value is missing or is not a code
    """

    amounts: dict[str, str]
    """
    Amounts, as returned by the server (a `dict` of strings)
    """

class Coupon:
    """
    A coupon (reward card)
    """

    card_id: str
    """
    Coupon ID (32 hex characters; pass to coupon_orders)
    """

    card_type: str
    """
    Coupon type, e.g. `commission`, `platform_fee_deduct`, `stock`, `quote`,
    `cash`
    """

    title: str
    """
    Title
    """

    title_sec: str
    """
    Secondary title
    """

    description: str
    """
    Description
    """

    detail: str
    """
    Terms and details
    """

    card_status: Type[CouponStatus]
    """
    Status
    """

    card_status_raw: Optional[int]
    """
    The server's numeric code of `card_status`, also when it is a code
    this SDK does not know (`card_status` is then `Unknown`); none when the
    value is missing or is not a code
    """

    start_time: Optional[datetime]
    """
    Start of validity
    """

    end_time: Optional[datetime]
    """
    End of validity (none when not set or when the coupon never expires;
    see `no_expiry`)
    """

    no_expiry: bool
    """
    Whether the coupon never expires (the server's end time is in or after
    2100)
    """

    activate_time: Optional[datetime]
    """
    Activation time (none when not activated)
    """

    amount: Optional[Decimal]
    """
    Amount
    """

    currency: str
    """
    Currency
    """

    available_trade_session: str
    """
    Trading sessions the coupon applies to, as display text
    """

    trade_sessions: List[str]
    """
    Trading sessions the coupon applies to, as returned by the server
    """

    subscription_id: str
    """
    Subscription ID, as returned by the server
    """

    ai_benefit: Optional[CouponAiBenefit]
    """
    Terms of an AI benefit coupon (none for other coupon types)
    """

    cash: Optional[CouponCash]
    """
    Terms of a cash coupon (none for other coupon types)
    """

    coffee_coupon: Optional[CouponCoffee]
    """
    Terms of a coffee coupon (none for other coupon types)
    """

    commission: Optional[CouponCommission]
    """
    Terms of a commission coupon (none for other coupon types)
    """

    crypto: Optional[CouponCrypto]
    """
    Terms of a crypto coupon (none for other coupon types)
    """

    finance_interest: Optional[CouponFinanceInterest]
    """
    Terms of a finance interest coupon (none for other coupon types)
    """

    fund_deduct: Optional[CouponFundDeduct]
    """
    Terms of a fund deduction coupon (none for other coupon types)
    """

    fundamental: Optional[CouponQuote]
    """
    Terms of a fundamental-data coupon (none for other coupon types)
    """

    ipo: Optional[CouponIpo]
    """
    Terms of an IPO coupon (none for other coupon types)
    """

    ipo_commission: Optional[CouponIpoCommission]
    """
    Terms of an IPO commission coupon (none for other coupon types)
    """

    ipo_interest: Optional[CouponIpoInterest]
    """
    Terms of an IPO interest coupon (none for other coupon types)
    """

    platform_fee_deduct: Optional[CouponPlatformFeeDeduct]
    """
    Terms of a platform fee deduction coupon (none for other coupon types)
    """

    quote: Optional[CouponQuote]
    """
    Terms of a quote (market data) coupon (none for other coupon types)
    """

    stock: Optional[CouponStock]
    """
    Terms of a stock coupon (none for other coupon types)
    """

    stock_fragment: Optional[CouponStockFragment]
    """
    Terms of a stock fragment coupon (none for other coupon types)
    """

class CouponsResponse:
    """
    Response for the coupon list
    """

    top_list: List[Coupon]
    """
    Pinned coupons shown above the list (repeated on every page)
    """

    list: List[Coupon]
    """
    Coupons on this page
    """

    bottom_list: List[Coupon]
    """
    Pinned coupons shown below the list (repeated on every page)
    """

    total: int
    """
    Total number of coupons
    """

    expired_count: int
    """
    Number of expired coupons
    """

class CouponOrder:
    """
    An order a coupon was applied to
    """

    order_id: str
    """
    Order ID
    """

    state: str
    """
    State text, as returned by the server
    """

    state_val: str
    """
    State value, as returned by the server (e.g. `FilledStatus`)
    """

    executed_price: Optional[Decimal]
    """
    Executed price
    """

    executed_quantity: Optional[Decimal]
    """
    Executed quantity
    """

    currency: str
    """
    Currency
    """

    settlement_currency: str
    """
    Settlement currency
    """

    rebate: Optional[Decimal]
    """
    Rebate amount
    """

    rebate_dt: str
    """
    Rebate date, as returned by the server
    """

class Deposit:
    """
    A deposit record
    """

    id: str
    """
    Record ID
    """

    created_at: Optional[datetime]
    """
    Created time
    """

    updated_at: Optional[datetime]
    """
    Updated time
    """

    currency: str
    """
    Currency
    """

    amount: Optional[Decimal]
    """
    Notified (applied) amount
    """

    receivable_amount: Optional[Decimal]
    """
    Received amount (`0` = not received yet)
    """

    state: str
    """
    State text, as returned by the server
    """

    state_code: Type[DepositState]
    """
    State code
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of `state_code`, also when it is a code
    this SDK does not know (`state_code` is then `Unknown`); none when the
    value is missing or is not a code
    """

    sub_state_code: int
    """
    Sub-state code, as returned by the server
    """

    bank_operation_type_id: str
    """
    Deposit method ID
    """

    bank_operation_type_name: str
    """
    Deposit method name
    """

    reference_no: str
    """
    Reference number
    """

    can_cancel: bool
    """
    Whether the deposit can still be cancelled
    """

    user_bank_swift_code: str
    """
    SWIFT code of the paying bank
    """

    voucher_count: int
    """
    Number of receipts uploaded with the deposit
    """

class Withdrawal:
    """
    A withdrawal record
    """

    id: str
    """
    Record ID
    """

    order_id: str
    """
    Order ID
    """

    created_at: Optional[datetime]
    """
    Created time
    """

    currency: str
    """
    Currency
    """

    amount: Optional[Decimal]
    """
    Applied amount
    """

    fee: Optional[Decimal]
    """
    Fee
    """

    settlement_amount: Optional[Decimal]
    """
    Amount paid out
    """

    state_code: Type[WithdrawalState]
    """
    State code
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of `state_code`, also when it is a code
    this SDK does not know (`state_code` is then `Unknown`); none when the
    value is missing or is not a code
    """

    raw_state: str
    """
    Raw state, as returned by the server
    """

    state_description: str
    """
    State display text, as returned by the server
    """

    bank_account: str
    """
    Receiving bank account number, as returned by the server (not masked)
    """

    display_bank_account: str
    """
    Receiving bank account, as displayed in the app
    """

    user_bank_swift_code: str
    """
    SWIFT code of the receiving bank
    """

    account_channel: str
    """
    Account channel
    """

class DepositsResponse:
    """
    One page of deposit records

    The server also returns a ``total``, but it follows the page size rather than the record count, so it is not modelled; see ``has_more``.
    """

    items: List[Deposit]
    """
    Deposit records, newest first
    """

    has_more: bool
    """
    A full page came back (as many records as the page size sent, at most 20), so the next page may hold more
    """

class WithdrawalsResponse:
    """
    Response for the withdrawal list
    """

    list: List[Withdrawal]
    """
    Withdrawal records
    """

    total: int
    """
    Total number of records
    """

    has_more: bool
    """
    A full page came back (as many records as the page size sent), so the
    next page may hold more
    """

class DepositDetail:
    """
    A deposit record's details

    Returned by ``deposit_detail``. Like ``Deposit``, the receipt images uploaded with the deposit are not modelled; only their number is (``voucher_count``).

    ``remark`` is the reviewer's note (for example why a deposit was rejected) only as the Longbridge app shows it to the customer: the server also returns notes meant for staff, and those are dropped while decoding, so the record never carries them.
    """

    id: str
    """
    Record ID
    """

    order_id: str
    """
    Order ID
    """

    bill_id: str
    """
    Bill ID
    """

    created_at: Optional[datetime]
    """
    Created time
    """

    updated_at: Optional[datetime]
    """
    Updated time
    """

    account_at: Optional[datetime]
    """
    Time the deposit was credited to the account
    """

    currency: str
    """
    Currency
    """

    amount: Optional[Decimal]
    """
    Notified (applied) amount
    """

    receivable_amount: Optional[Decimal]
    """
    Received amount (``0`` = not received yet)
    """

    fee: Optional[Decimal]
    """
    Fee
    """

    state: str
    """
    State text, as returned by the server
    """

    state_code: Type[DepositState]
    """
    State code
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of ``state_code``, also when it is a code this SDK does not know (``state_code`` is then ``Unknown``); ``None`` when the value is missing or is not a code
    """

    sub_state_code: int
    """
    Sub-state code, as returned by the server
    """

    remark: Optional[str]
    """
    The reviewer's note on the deposit (e.g. why it was rejected), trimmed, as the Longbridge app shows it to the customer: present only when the server marks it customer-visible, the deposit is not credited, and the note is not blank; ``None`` otherwise
    """

    client_to_see_remark: bool
    """
    Whether the server marks the reviewer's note customer-visible (the app also hides it once the deposit is credited; see ``remark``)
    """

    bank_operation_type_id: str
    """
    Deposit method ID
    """

    bank_operation_type_name: str
    """
    Deposit method name
    """

    reference_no: str
    """
    Reference number
    """

    channel_serial_no: str
    """
    Serial number of the payment channel
    """

    can_cancel: bool
    """
    Whether the deposit can still be cancelled
    """

    can_reminder: bool
    """
    Whether a reminder can be sent for the deposit
    """

    account_channel: str
    """
    Account channel
    """

    account_no: str
    """
    Securities account number
    """

    lb_bank_name: str
    """
    Name of the receiving (Longbridge) bank
    """

    lb_bank_account: str
    """
    Account number at the receiving (Longbridge) bank
    """

    lb_bank_code: str
    """
    Code of the receiving (Longbridge) bank
    """

    lb_bank_addr: str
    """
    Address of the receiving (Longbridge) bank
    """

    lb_bank_user_name: str
    """
    Account holder name at the receiving (Longbridge) bank
    """

    fps_account: str
    """
    FPS account
    """

    to_bank_id: str
    """
    ID of the receiving bank
    """

    to_bank_name: str
    """
    Name of the receiving bank
    """

    user_bank_name: str
    """
    Name of the paying bank
    """

    user_bank_account: str
    """
    Account number at the paying bank, as returned by the server
    """

    user_bank_swift_code: str
    """
    SWIFT code of the paying bank
    """

    user_card_id: str
    """
    ID of the paying bank card
    """

    ant_user_bank_name: str
    """
    Name of the paying bank (Ant Bank deposits)
    """

    modify_fields: List[str]
    """
    Fields the customer is asked to correct, as returned by the server
    """

    need_modify_field_type: int
    """
    Kind of correction requested, as returned by the server
    """

    voucher_count: int
    """
    Number of receipts uploaded with the deposit
    """

class WithdrawalProgressSubStep:
    """
    One sub-step of a withdrawal progress step
    """

    node: str
    """
    Node key, as returned by the server
    """

    title: str
    """
    Title
    """

    time: Optional[datetime]
    """
    Time the sub-step happened
    """

class WithdrawalProgressStep:
    """
    One step of a withdrawal's progress (applied, reviewed, remitted, ...)
    """

    node: str
    """
    Node key, as returned by the server
    """

    phase: str
    """
    Phase, as returned by the server
    """

    title: str
    """
    Title
    """

    desc: str
    """
    Description
    """

    state: int
    """
    State code of the step, as returned by the server
    """

    time: Optional[datetime]
    """
    Time the step happened
    """

    estimate_time: Optional[datetime]
    """
    Estimated time of the step, when it has not happened yet
    """

    estimate_desc: str
    """
    Description of the estimate
    """

    sub_steps: List[WithdrawalProgressSubStep]
    """
    Sub-steps (the server's ``sub_items``)
    """

class WithdrawalDetail:
    """
    A withdrawal record's details

    Returned by ``withdrawal_detail``. The payee's name and postal address (the server's ``name``, ``bank_account_name`` and ``payee_address``) and the history of payee-card changes (``records``, ``to_be_changed_card``) are not modelled: like the other account APIs, the SDK leaves out the holder's personal details.

    ``admin_remark`` and ``statement_remark`` are the notes the Longbridge app shows the customer on the withdrawal's detail page.
    """

    id: str
    """
    Record ID
    """

    order_id: str
    """
    Order ID
    """

    external_order_no: str
    """
    External order number
    """

    created_at: Optional[datetime]
    """
    Created time
    """

    updated_at: Optional[datetime]
    """
    Updated time
    """

    currency: str
    """
    Currency
    """

    amount: Optional[Decimal]
    """
    Applied amount
    """

    fee: Optional[Decimal]
    """
    Fee
    """

    mmf_fee: Optional[Decimal]
    """
    Money-market fund fee
    """

    settlement: str
    """
    Settlement, as returned by the server
    """

    state_code: Type[WithdrawalState]
    """
    State code (the server's ``state``)
    """

    state_code_raw: Optional[int]
    """
    The server's numeric code of ``state_code``, also when it is a code this SDK does not know (``state_code`` is then ``Unknown``); ``None`` when the value is missing or is not a code
    """

    state_description: str
    """
    State display text, as returned by the server
    """

    admin_remark: str
    """
    Note on the withdrawal from Longbridge, shown to the customer in the app
    """

    statement_remark: str
    """
    Note on the withdrawal's statement, shown to the customer in the app
    """

    apply_type: int
    """
    Application type, as returned by the server
    """

    payment_method: str
    """
    Payment method, as returned by the server
    """

    account_channel: str
    """
    Account channel
    """

    securities_account: str
    """
    Securities account number
    """

    card_id: str
    """
    ID of the receiving bank card
    """

    bank: str
    """
    Name of the receiving bank
    """

    bank_en: str
    """
    English name of the receiving bank
    """

    account: str
    """
    Receiving bank account number, as returned by the server
    """

    swift_code: str
    """
    SWIFT code of the receiving bank
    """

    can_edit_address: bool
    """
    Whether the payee address can still be edited
    """

    can_edit_card: bool
    """
    Whether the receiving card can still be changed
    """

    progress: List[WithdrawalProgressStep]
    """
    Progress steps, in order
    """

class AssetContext:
    """
    Asset context

    Args:
        config: Configuration object
    """

    def __init__(self, config: Config) -> None: ...
    def statements(
        self, statement_type: Type[StatementType], start_date: int = 1, limit: int = 20
    ) -> GetStatementListResponse:
        """
        Get statement data list

        Args:
            statement_type: Statement type (StatementType.Daily or StatementType.Monthly)
            start_date: Start date for pagination (default 1)
            limit: Number of results (default 20)

        Returns:
            Statement list response

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, StatementType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.statements(StatementType.Daily)
                for item in resp.list:
                    print(item.dt, item.file_key)
        """
        ...

    def statement_download_url(self, file_key: str) -> GetStatementResponse:
        """
        Get statement data download URL

        Args:
            file_key: File key obtained from the statements list

        Returns:
            Statement download URL response

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, StatementType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.statements(StatementType.Daily)
                if resp.list:
                    url_resp = ctx.statement_download_url(resp.list[0].file_key)
                    print(url_resp.url)
        """
        ...

    def bank_cards(self) -> List[BankCard]:
        """
        Get the linked bank cards, with their verification, binding and authorization (eDDA, bank securities account, FPS) status.

        AP accounts only: US data-center accounts get a region error.

        Returns:
            List[BankCard]

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.bank_cards()
                for card in resp:
                    print(card.bank, card.status)
        """
        ...

    def edda_applications(self, card_id: str, currency: str) -> List[EddaApplication]:
        """
        Get the eDDA authorization applications of a bank card in one currency.
        The card id must be all digits; any other value fails with an error
        before anything is sent.

        AP accounts only: US data-center accounts get a region error.

        Args:
            card_id: Bank card ID (``BankCard.id``)
            currency: Authorized currency, e.g. ``HKD`` or ``USD``

        Returns:
            List[EddaApplication]

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.edda_applications("12345", "HKD")
                print(resp)
        """
        ...

    def stock_transfers_in(
        self,
        market: Optional[str] = None,
        state: Optional[Type[StockTransferInState]] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> StockTransferInResponse:
        """
        Get stock transfer-in applications (another broker to this account).

        AP accounts only: US data-center accounts get a region error.

        Args:
            market: Filter by market (``HK``, ``US``, ``CN``, ``SG``)
            state: Filter by state (sent to the server as its server code,
                ``StockTransferInState.X.code``; ``StockTransferInState.Unknown`` is ignored)
            start: Only applications created at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only applications created at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            page: Page number (default 1)
            size: Page size (default 20, max 50)

        Returns:
            StockTransferInResponse

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.stock_transfers_in(market="HK")
                for record in resp.records:
                    print(record.broker, record.state_code)
        """
        ...

    def stock_transfers_out(
        self,
        market: Optional[str] = None,
        state: Optional[Type[StockTransferOutState]] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[StockTransferOut]:
        """
        Get stock transfer-out applications (this account to another broker).

        AP accounts only: US data-center accounts get a region error.

        Args:
            market: Filter by market (``HK``, ``US``, ``CN``, ``SG``)
            state: Filter by state (sent to the server as its server code,
                ``StockTransferOutState.X.code``; ``StockTransferOutState.Unknown`` is ignored)
            start: Only applications created at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only applications created at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            page: Page number (default 1)
            size: Page size (default 20, max 50)

        Returns:
            List[StockTransferOut]

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.stock_transfers_out()
                for record in resp:
                    print(record.broker, record.state_code)
        """
        ...

    def reward_records(
        self,
        page: Optional[int] = None,
        page_size: Optional[int] = None,
        reward_type: Optional[Type[RewardType]] = None,
    ) -> RewardRecordsResponse:
        """
        Get reward records from the reward center (cash, gifts, coupons, task rewards).

        The route has no date filter: to find rewards in a time range, page through
        the records and filter on their times.

        AP accounts only: US data-center accounts get a region error.

        Args:
            page: Page number (default 1)
            page_size: Page size (max 50)
            reward_type: Filter by reward type (default: all types; ``RewardType.Unknown``
                is ignored)

        Returns:
            RewardRecordsResponse

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.reward_records(reward_type=RewardType.Cash)
                for record in resp.list:
                    print(record.title, record.status)
        """
        ...

    def coupons(
        self,
        page: Optional[int] = None,
        page_size: Optional[int] = None,
        expired: bool = False,
        card_type: Optional[str] = None,
    ) -> CouponsResponse:
        """
        Get coupons (reward cards). The pinned ``top_list`` / ``bottom_list`` are repeated on every page.

        AP accounts only: US data-center accounts get a region error.

        Args:
            page: Page number (default 1)
            page_size: Page size (max 50)
            expired: List expired coupons instead of the ones that have not expired
            card_type: Filter by coupon type (e.g. ``commission``, ``platform_fee_deduct``, ``stock``, ``quote``, ``cash``)

        Returns:
            CouponsResponse

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.coupons()
                for coupon in resp.list:
                    print(coupon.card_id, coupon.title, coupon.card_status)
        """
        ...

    def coupon_orders(self, card_id: str, order_type: Type[CouponOrderType]) -> List[CouponOrder]:
        """
        Get the orders a coupon was applied to. The gateway rate-limits this route tightly per member, so avoid calling it concurrently.
        The card id must be 32 hex characters; any other value fails with an
        error before anything is sent.

        AP accounts only: US data-center accounts get a region error.

        Args:
            card_id: Coupon ID (``Coupon.card_id``, 32 hex characters; not a bank card ID)
            order_type: ``CouponOrderType.Locked`` (in progress) or ``CouponOrderType.Settled`` (rebate settled)

        Returns:
            List[CouponOrder]

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.coupon_orders("bd6b0000000000000000000000000000", CouponOrderType.Settled)
                print(resp)
        """
        ...

    def deposits(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        states: Optional[List[Type[DepositState]]] = None,
        currencies: Optional[List[str]] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
    ) -> DepositsResponse:
        """
        Get one page of deposit records. The server's total follows the page size rather than the record count, so it is not returned; ``has_more`` reports a full page instead. The page size is always sent: at most 20, default 20.

        AP accounts only: US data-center accounts get a region error.

        Args:
            page: Page number (default 1)
            size: Page size (default 20, max 20; larger values are sent as 20, because the deposit list returns a short 10-record page for them, and 0 or a negative value as the default 20)
            states: Filter by states (``DepositState.Unknown`` is ignored)
            currencies: Filter by currencies (e.g. ``HKD``, ``USD``)
            start: Only deposits applied at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only deposits applied at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset

        Returns:
            DepositsResponse

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.deposits(currencies=["HKD"])
                for deposit in resp.items:
                    print(deposit.amount, deposit.state_code)
                print("more:", resp.has_more)
        """
        ...

    def withdrawals(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
    ) -> WithdrawalsResponse:
        """
        Get withdrawal records. The response's ``has_more`` reports a full
        page of the size sent (default 20, at most 50).

        AP accounts only: US data-center accounts get a region error.

        Args:
            page: Page number (default 1)
            size: Page size (default 20, max 50; larger values are sent as 50, and 0 or a negative value as the default 20)
            start: Only withdrawals applied at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only withdrawals applied at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset

        Returns:
            WithdrawalsResponse

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config, RewardType, CouponOrderType

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.withdrawals()
                for withdrawal in resp.list:
                    print(withdrawal.amount, withdrawal.state)
        """
        ...

    def deposit_detail(self, id: str) -> DepositDetail:
        """
        Get the details of one deposit record

        ``id`` is a deposit record's ``id`` (from ``deposits``). Unlike the list, the details carry the reviewer's note
        as the app shows it to the customer (``DepositDetail.remark``; notes
        meant for staff are dropped), the receiving and paying banks and the
        fee.

        An empty ``id`` raises ``OpenApiException`` with code ``-400001`` before
        any request. An ``id`` the account has no record of usually raises
        ``OpenApiException`` with the server's own code ``203501`` (whose
        message reads like a server error), which a real server error can also
        return, so it is not proof that the record does not exist; an empty
        record from the server raises it with code ``-404001``.

        AP accounts only: US data-center accounts get a region error.

        Path: ``GET /v1/account/deposits/{id}``

        Args:
            id: Deposit record ID

        Returns:
            DepositDetail

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.deposits()
                if resp.items:
                    detail = ctx.deposit_detail(resp.items[0].id)
                    print(detail)
        """
        ...

    def withdrawal_detail(self, id: str) -> WithdrawalDetail:
        """
        Get the details of one withdrawal record

        ``id`` is a withdrawal record's ``id`` (from ``withdrawals``). Unlike the list, the details carry the notes shown to the
        customer (``WithdrawalDetail.admin_remark``,
        ``WithdrawalDetail.statement_remark``), the receiving bank and the
        progress steps.

        An empty ``id`` raises ``OpenApiException`` with code ``-400001`` before
        any request. An ``id`` the account has no record of usually raises
        ``OpenApiException`` with the server's own code ``2031000`` (whose
        message reads "system busy"), which a real server error can also
        return, so it is not proof that the record does not exist; an empty
        record from the server raises it with code ``-404001``.

        AP accounts only: US data-center accounts get a region error.

        Path: ``GET /v1/account/withdrawals/{id}``

        Args:
            id: Withdrawal record ID

        Returns:
            WithdrawalDetail

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, AssetContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = AssetContext(config)

                resp = ctx.withdrawals()
                if resp.list:
                    detail = ctx.withdrawal_detail(resp.list[0].id)
                    print(detail)
        """
        ...

class AsyncAssetContext:
    """
    Async asset context for use with asyncio. Create via `AsyncAssetContext.create(config)` and await inside asyncio.
    All I/O methods return awaitables.
    """

    @classmethod
    def create(cls: Type[AsyncAssetContext], config: Config) -> AsyncAssetContext:
        """
        Create an async asset context.

        Args:
            config: Configuration object.

        Returns:
            AsyncAssetContext instance.

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, StatementType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.statements(StatementType.Daily)
                    for item in resp.list:
                        print(item.dt, item.file_key)

                asyncio.run(main())
        """
        ...

    def statements(
        self, statement_type: Type[StatementType], start_date: int = 1, limit: int = 20
    ) -> Awaitable[GetStatementListResponse]:
        """
        Get statement data list. Returns an awaitable.

        Args:
            statement_type: Statement type (StatementType.Daily or StatementType.Monthly)
            start_date: Start date for pagination (default 1)
            limit: Number of results (default 20)

        Returns:
            Statement list response

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, StatementType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.statements(StatementType.Daily, limit=5)
                    for item in resp.list:
                        print(item.dt, item.file_key)

                asyncio.run(main())
        """
        ...

    def statement_download_url(self, file_key: str) -> Awaitable[GetStatementResponse]:
        """
        Get statement data download URL. Returns an awaitable.

        Args:
            file_key: File key obtained from the statements list

        Returns:
            Statement download URL response

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, StatementType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.statements(StatementType.Daily)
                    if resp.list:
                        url_resp = await ctx.statement_download_url(resp.list[0].file_key)
                        print(url_resp.url)

                asyncio.run(main())
        """
        ...

    def bank_cards(self) -> Awaitable[List[BankCard]]:
        """
        Get the linked bank cards, with their verification, binding and authorization (eDDA, bank securities account, FPS) status.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Returns:
            List[BankCard]

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.bank_cards()
                    for card in resp:
                        print(card.bank, card.status)

                asyncio.run(main())
        """
        ...

    def edda_applications(self, card_id: str, currency: str) -> Awaitable[List[EddaApplication]]:
        """
        Get the eDDA authorization applications of a bank card in one currency.
        The card id must be all digits; any other value fails with an error
        before anything is sent.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            card_id: Bank card ID (``BankCard.id``)
            currency: Authorized currency, e.g. ``HKD`` or ``USD``

        Returns:
            List[EddaApplication]

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.edda_applications("12345", "HKD")
                    print(resp)

                asyncio.run(main())
        """
        ...

    def stock_transfers_in(
        self,
        market: Optional[str] = None,
        state: Optional[Type[StockTransferInState]] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> Awaitable[StockTransferInResponse]:
        """
        Get stock transfer-in applications (another broker to this account).

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            market: Filter by market (``HK``, ``US``, ``CN``, ``SG``)
            state: Filter by state (sent to the server as its server code,
                ``StockTransferInState.X.code``; ``StockTransferInState.Unknown`` is ignored)
            start: Only applications created at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only applications created at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            page: Page number (default 1)
            size: Page size (default 20, max 50)

        Returns:
            StockTransferInResponse

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.stock_transfers_in(market="HK")
                    for record in resp.records:
                        print(record.broker, record.state_code)

                asyncio.run(main())
        """
        ...

    def stock_transfers_out(
        self,
        market: Optional[str] = None,
        state: Optional[Type[StockTransferOutState]] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> Awaitable[List[StockTransferOut]]:
        """
        Get stock transfer-out applications (this account to another broker).

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            market: Filter by market (``HK``, ``US``, ``CN``, ``SG``)
            state: Filter by state (sent to the server as its server code,
                ``StockTransferOutState.X.code``; ``StockTransferOutState.Unknown`` is ignored)
            start: Only applications created at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only applications created at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            page: Page number (default 1)
            size: Page size (default 20, max 50)

        Returns:
            List[StockTransferOut]

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.stock_transfers_out()
                    for record in resp:
                        print(record.broker, record.state_code)

                asyncio.run(main())
        """
        ...

    def reward_records(
        self,
        page: Optional[int] = None,
        page_size: Optional[int] = None,
        reward_type: Optional[Type[RewardType]] = None,
    ) -> Awaitable[RewardRecordsResponse]:
        """
        Get reward records from the reward center (cash, gifts, coupons, task rewards).

        The route has no date filter: to find rewards in a time range, page through
        the records and filter on their times.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            page: Page number (default 1)
            page_size: Page size (max 50)
            reward_type: Filter by reward type (default: all types; ``RewardType.Unknown``
                is ignored)

        Returns:
            RewardRecordsResponse

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.reward_records(reward_type=RewardType.Cash)
                    for record in resp.list:
                        print(record.title, record.status)

                asyncio.run(main())
        """
        ...

    def coupons(
        self,
        page: Optional[int] = None,
        page_size: Optional[int] = None,
        expired: bool = False,
        card_type: Optional[str] = None,
    ) -> Awaitable[CouponsResponse]:
        """
        Get coupons (reward cards). The pinned ``top_list`` / ``bottom_list`` are repeated on every page.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            page: Page number (default 1)
            page_size: Page size (max 50)
            expired: List expired coupons instead of the ones that have not expired
            card_type: Filter by coupon type (e.g. ``commission``, ``platform_fee_deduct``, ``stock``, ``quote``, ``cash``)

        Returns:
            CouponsResponse

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.coupons()
                    for coupon in resp.list:
                        print(coupon.card_id, coupon.title, coupon.card_status)

                asyncio.run(main())
        """
        ...

    def coupon_orders(self, card_id: str, order_type: Type[CouponOrderType]) -> Awaitable[List[CouponOrder]]:
        """
        Get the orders a coupon was applied to. The gateway rate-limits this route tightly per member, so avoid calling it concurrently.
        The card id must be 32 hex characters; any other value fails with an
        error before anything is sent.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            card_id: Coupon ID (``Coupon.card_id``, 32 hex characters; not a bank card ID)
            order_type: ``CouponOrderType.Locked`` (in progress) or ``CouponOrderType.Settled`` (rebate settled)

        Returns:
            List[CouponOrder]

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.coupon_orders("bd6b0000000000000000000000000000", CouponOrderType.Settled)
                    print(resp)

                asyncio.run(main())
        """
        ...

    def deposits(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        states: Optional[List[Type[DepositState]]] = None,
        currencies: Optional[List[str]] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
    ) -> Awaitable[DepositsResponse]:
        """
        Get one page of deposit records. The server's total follows the page size rather than the record count, so it is not returned; ``has_more`` reports a full page instead. The page size is always sent: at most 20, default 20.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            page: Page number (default 1)
            size: Page size (default 20, max 20; larger values are sent as 20, because the deposit list returns a short 10-record page for them, and 0 or a negative value as the default 20)
            states: Filter by states (``DepositState.Unknown`` is ignored)
            currencies: Filter by currencies (e.g. ``HKD``, ``USD``)
            start: Only deposits applied at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only deposits applied at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset

        Returns:
            DepositsResponse

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.deposits(currencies=["HKD"])
                    for deposit in resp.items:
                        print(deposit.amount, deposit.state_code)
                    print("more:", resp.has_more)

                asyncio.run(main())
        """
        ...

    def withdrawals(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        start: Optional[datetime] = None,
        end: Optional[datetime] = None,
    ) -> Awaitable[WithdrawalsResponse]:
        """
        Get withdrawal records. The response's ``has_more`` reports a full
        page of the size sent (default 20, at most 50).

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Args:
            page: Page number (default 1)
            size: Page size (default 20, max 50; larger values are sent as 50, and 0 or a negative value as the default 20)
            start: Only withdrawals applied at or after this time. A naive ``datetime`` is read as UTC; an aware one by its own offset
            end: Only withdrawals applied at or before this time. A naive ``datetime`` is read as UTC; an aware one by its own offset

        Returns:
            WithdrawalsResponse

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext, RewardType, CouponOrderType

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.withdrawals()
                    for withdrawal in resp.list:
                        print(withdrawal.amount, withdrawal.state)

                asyncio.run(main())
        """
        ...

    def deposit_detail(self, id: str) -> Awaitable[DepositDetail]:
        """
        Get the details of one deposit record

        ``id`` is a deposit record's ``id`` (from ``deposits``). Unlike the list, the details carry the reviewer's note
        as the app shows it to the customer (``DepositDetail.remark``; notes
        meant for staff are dropped), the receiving and paying banks and the
        fee.

        An empty ``id`` raises ``OpenApiException`` with code ``-400001`` before
        any request. An ``id`` the account has no record of usually raises
        ``OpenApiException`` with the server's own code ``203501`` (whose
        message reads like a server error), which a real server error can also
        return, so it is not proof that the record does not exist; an empty
        record from the server raises it with code ``-404001``.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Path: ``GET /v1/account/deposits/{id}``

        Args:
            id: Deposit record ID

        Returns:
            DepositDetail

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.deposits()
                    if resp.items:
                        detail = await ctx.deposit_detail(resp.items[0].id)
                        print(detail)

                asyncio.run(main())
        """
        ...

    def withdrawal_detail(self, id: str) -> Awaitable[WithdrawalDetail]:
        """
        Get the details of one withdrawal record

        ``id`` is a withdrawal record's ``id`` (from ``withdrawals``). Unlike the list, the details carry the notes shown to the
        customer (``WithdrawalDetail.admin_remark``,
        ``WithdrawalDetail.statement_remark``), the receiving bank and the
        progress steps.

        An empty ``id`` raises ``OpenApiException`` with code ``-400001`` before
        any request. An ``id`` the account has no record of usually raises
        ``OpenApiException`` with the server's own code ``2031000`` (whose
        message reads "system busy"), which a real server error can also
        return, so it is not proof that the record does not exist; an empty
        record from the server raises it with code ``-404001``.

        AP accounts only: US data-center accounts get a region error. Returns an awaitable.

        Path: ``GET /v1/account/withdrawals/{id}``

        Args:
            id: Withdrawal record ID

        Returns:
            WithdrawalDetail

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, Config, AsyncAssetContext

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncAssetContext.create(config)
                    resp = await ctx.withdrawals()
                    if resp.list:
                        detail = await ctx.withdrawal_detail(resp.list[0].id)
                        print(detail)

                asyncio.run(main())
        """
        ...

class TopicAuthor:
    """
    Topic author
    """

    member_id: str
    """
    Member ID
    """
    name: str
    """
    Display name
    """
    avatar: str
    """
    Avatar URL
    """

class TopicImage:
    """
    Topic image
    """

    url: str
    """
    Original image URL
    """
    sm: str
    """
    Small thumbnail URL
    """
    lg: str
    """
    Large image URL
    """

class OwnedTopic:
    """
    Topic created by the current authenticated user
    """

    id: str
    """
    Topic ID
    """
    title: str
    """
    Title
    """
    description: str
    """
    Plain text excerpt
    """
    body: str
    """
    Markdown body
    """
    author: TopicAuthor
    """
    Author
    """
    tickers: List[str]
    """
    Related stock tickers
    """
    hashtags: List[str]
    """
    Hashtag names
    """
    images: List[TopicImage]
    """
    Images
    """
    likes_count: int
    """
    Likes count
    """
    comments_count: int
    """
    Comments count
    """
    views_count: int
    """
    Views count
    """
    shares_count: int
    """
    Shares count
    """
    topic_type: str
    """
    Content type: "article" or "post"
    """
    detail_url: str
    """
    URL to the full topic page
    """
    created_at: datetime
    """
    Created time
    """
    updated_at: datetime
    """
    Updated time
    """

class TopicReply:
    """
    A reply on a topic
    """

    id: str
    """
    Reply ID
    """
    topic_id: str
    """
    Topic ID this reply belongs to
    """
    body: str
    """
    Reply body (plain text)
    """
    reply_to_id: str
    """
    ID of the parent reply ("0" means top-level)
    """
    author: TopicAuthor
    """
    Author info
    """
    images: List[TopicImage]
    """
    Attached images
    """
    likes_count: int
    """
    Likes count
    """
    comments_count: int
    """
    Nested replies count
    """
    created_at: datetime
    """
    Created time
    """

class ContentContext:
    """
    Content context

    Args:
        config: Configuration object
    """

    def __init__(self, config: Config) -> None: ...
    def my_topics(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        topic_type: Optional[str] = None,
    ) -> List[OwnedTopic]:
        """
        Get topics created by the current authenticated user

        Args:
            page: Page number (default 1)
            size: Page size (default 50, range 1-500)
            topic_type: Filter by type: "article" or "post"; empty returns all

        Returns:
            List of owned topics

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topics = ctx.my_topics(size=20)
                for t in topics:
                    print(t.id, t.title)
        """
        ...

    def create_topic(
        self,
        title: str,
        body: str,
        topic_type: Optional[str] = None,
        tickers: Optional[List[str]] = None,
        hashtags: Optional[List[str]] = None,
    ) -> str:
        """
        Create a new community topic

        Args:
            title: Topic title (required for "article"; optional for "post")
            body: Topic body (plain text for "post", Markdown for "article")
            topic_type: "post" (default) or "article"
            tickers: Associated stock symbols, e.g. ["700.HK"], max 10
            hashtags: Hashtag names, max 5

        Returns:
            The new topic ID

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topic_id = ctx.create_topic(
                    title="My Article",
                    body="Hello world",
                    topic_type="article",
                    tickers=["700.HK"],
                )
                print(topic_id)
        """
        ...

    def topics(self, symbol: str) -> List[TopicItem]:
        """
        Get discussion topics list for a symbol

        Args:
            symbol: Security symbol, e.g. "700.HK"

        Returns:
            List of topic items

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topics = ctx.topics("700.HK")
                for t in topics:
                    print(t.id, t.title)
        """
        ...

    def news(self, symbol: str) -> List[NewsItem]:
        """
        Get news list for a symbol

        Args:
            symbol: Security symbol, e.g. "700.HK"

        Returns:
            List of news items

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                news = ctx.news("700.HK")
                for n in news:
                    print(n.id, n.title)
        """
        ...

    def topic_detail(self, id: str) -> OwnedTopic:
        """
        Get full details of a topic by its ID

        Args:
            id: Topic ID

        Returns:
            Full topic detail

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topic = ctx.topic_detail("123456")
                print(topic.title, topic.body)
        """
        ...

    def list_topic_replies(
        self,
        topic_id: str,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[TopicReply]:
        """
        List replies on a topic

        Args:
            topic_id: Topic ID
            page: Page number (default 1)
            size: Page size (default 20, range 1-50)

        Returns:
            List of topic replies

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                replies = ctx.list_topic_replies("123456")
                for r in replies:
                    print(r.id, r.body)
        """
        ...

    def create_topic_reply(
        self,
        topic_id: str,
        body: str,
        reply_to_id: Optional[str] = None,
    ) -> TopicReply:
        """
        Post a reply to a community topic

        Args:
            topic_id: Topic ID
            body: Reply body (plain text only)
            reply_to_id: ID of the parent reply to nest under; empty or "0" for top-level

        Returns:
            The created reply

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                reply = ctx.create_topic_reply("123456", "Great post!")
                print(reply.id)
        """
        ...

class AsyncContentContext:
    """
    Async content context. Create via ``AsyncContentContext.create(config)`` and
    await inside asyncio. All I/O methods return awaitables.
    """

    @classmethod
    def create(cls, config: Config) -> AsyncContentContext: ...
    async def my_topics(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        topic_type: Optional[str] = None,
    ) -> List[OwnedTopic]:
        """
        Get topics created by the current authenticated user

        Args:
            page: Page number (default 1)
            size: Page size (default 50, range 1-500)
            topic_type: Filter by type: "article" or "post"; empty returns all

        Returns:
            List of owned topics

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    topics = await ctx.my_topics(size=20)
                    for t in topics:
                        print(t.id, t.title)

                asyncio.run(main())
        """
        ...

    async def create_topic(
        self,
        title: str,
        body: str,
        topic_type: Optional[str] = None,
        tickers: Optional[List[str]] = None,
        hashtags: Optional[List[str]] = None,
    ) -> str:
        """
        Create a new community topic

        Args:
            title: Topic title (required for "article"; optional for "post")
            body: Topic body (plain text for "post", Markdown for "article")
            topic_type: "post" (default) or "article"
            tickers: Associated stock symbols, e.g. ["700.HK"], max 10
            hashtags: Hashtag names, max 5

        Returns:
            The new topic ID

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    topic_id = await ctx.create_topic(
                        title="My Article",
                        body="Hello world",
                        topic_type="article",
                        tickers=["700.HK"],
                    )
                    print(topic_id)

                asyncio.run(main())
        """
        ...

    async def topics(self, symbol: str) -> List[TopicItem]:
        """
        Get discussion topics list for a symbol

        Args:
            symbol: Security symbol, e.g. "700.HK"

        Returns:
            List of topic items

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    topics = await ctx.topics("700.HK")
                    for t in topics:
                        print(t.id, t.title)

                asyncio.run(main())
        """
        ...

    async def news(self, symbol: str) -> List[NewsItem]:
        """
        Get news list for a symbol

        Args:
            symbol: Security symbol, e.g. "700.HK"

        Returns:
            List of news items

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    news = await ctx.news("700.HK")
                    for n in news:
                        print(n.id, n.title)

                asyncio.run(main())
        """
        ...

    async def topic_detail(self, id: str) -> OwnedTopic:
        """
        Get full details of a topic by its ID

        Args:
            id: Topic ID

        Returns:
            Full topic detail

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    topic = await ctx.topic_detail("123456")
                    print(topic.title, topic.body)

                asyncio.run(main())
        """
        ...

    async def list_topic_replies(
        self,
        topic_id: str,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[TopicReply]:
        """
        List replies on a topic

        Args:
            topic_id: Topic ID
            page: Page number (default 1)
            size: Page size (default 20, range 1-50)

        Returns:
            List of topic replies

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    replies = await ctx.list_topic_replies("123456")
                    for r in replies:
                        print(r.id, r.body)

                asyncio.run(main())
        """
        ...

    async def create_topic_reply(
        self,
        topic_id: str,
        body: str,
        reply_to_id: Optional[str] = None,
    ) -> TopicReply:
        """
        Post a reply to a community topic

        Args:
            topic_id: Topic ID
            body: Reply body (plain text only)
            reply_to_id: ID of the parent reply to nest under; empty or "0" for top-level

        Returns:
            The created reply

        Examples:
            ::

                import asyncio
                from longbridge.openapi import OAuthBuilder, AsyncContentContext, Config

                async def main():
                    oauth = await OAuthBuilder("your-client-id").build_async(
                        lambda url: print("Visit:", url)
                    )
                    config = Config.from_oauth(oauth)
                    ctx = AsyncContentContext.create(config)
                    reply = await ctx.create_topic_reply("123456", "Great post!")
                    print(reply.id)

                asyncio.run(main())
        """
        ...

# ── FundamentalContext ────────────────────────────────────────────

    async def create_topic(
        self,
        title: str,
        body: str,
        topic_type: Optional[str] = None,
        tickers: Optional[List[str]] = None,
        hashtags: Optional[List[str]] = None,
    ) -> str:
        """
        Create a new community topic

        Args:
            title: Topic title (required for "article"; optional for "post")
            body: Topic body (plain text for "post", Markdown for "article")
            topic_type: "post" (default) or "article"
            tickers: Associated stock symbols, e.g. ["700.HK"], max 10
            hashtags: Hashtag names, max 5

        Returns:
            The new topic ID

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topic_id = ctx.create_topic(
                    title="My Article",
                    body="Hello world",
                    topic_type="article",
                    tickers=["700.HK"],
                )
                print(topic_id)
        """
        ...

    async def create_topic_reply(
        self,
        topic_id: str,
        body: str,
        reply_to_id: Optional[str] = None,
    ) -> TopicReply:
        """
        Post a reply to a community topic

        Args:
            topic_id: Topic ID
            body: Reply body (plain text only)
            reply_to_id: ID of the parent reply to nest under; empty or "0" for top-level

        Returns:
            The created reply

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                reply = ctx.create_topic_reply("123456", "Great post!")
                print(reply.id)
        """
        ...

    async def list_topic_replies(
        self,
        topic_id: str,
        page: Optional[int] = None,
        size: Optional[int] = None,
    ) -> List[TopicReply]:
        """
        List replies on a topic

        Args:
            topic_id: Topic ID
            page: Page number (default 1)
            size: Page size (default 20, range 1-50)

        Returns:
            List of topic replies

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                replies = ctx.list_topic_replies("123456")
                for r in replies:
                    print(r.id, r.body)
        """
        ...

    async def my_topics(
        self,
        page: Optional[int] = None,
        size: Optional[int] = None,
        topic_type: Optional[str] = None,
    ) -> List[OwnedTopic]:
        """
        Get topics created by the current authenticated user

        Args:
            page: Page number (default 1)
            size: Page size (default 50, range 1-500)
            topic_type: Filter by type: "article" or "post"; empty returns all

        Returns:
            List of owned topics

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topics = ctx.my_topics(size=20)
                for t in topics:
                    print(t.id, t.title)
        """
        ...

    async def news(self, symbol: str) -> List[NewsItem]:
        """
        Get news list for a symbol

        Args:
            symbol: Security symbol, e.g. "700.HK"

        Returns:
            List of news items

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                news = ctx.news("700.HK")
                for n in news:
                    print(n.id, n.title)
        """
        ...

    async def topic_detail(self, id: str) -> OwnedTopic:
        """
        Get full details of a topic by its ID

        Args:
            id: Topic ID

        Returns:
            Full topic detail

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topic = ctx.topic_detail("123456")
                print(topic.title, topic.body)
        """
        ...

    async def topics(self, symbol: str) -> List[TopicItem]:
        """
        Get discussion topics list for a symbol

        Args:
            symbol: Security symbol, e.g. "700.HK"

        Returns:
            List of topic items

        Examples:
            ::

                from longbridge.openapi import OAuthBuilder, ContentContext, Config

                oauth = OAuthBuilder("your-client-id").build(
                    lambda url: print("Visit:", url)
                )
                config = Config.from_oauth(oauth)
                ctx = ContentContext(config)
                topics = ctx.topics("700.HK")
                for t in topics:
                    print(t.id, t.title)
        """
        ...

class FinancialReports:
    """
    Financial reports response.

    ``list`` contains raw nested data keyed by report kind
    (``"IS"``, ``"BS"``, ``"CF"``).
    """

    list: object
    """Raw financial data dict (IS/BS/CF indicators)"""


class DividendItem:
    """One dividend or distribution event."""

    symbol: str
    """Security symbol, e.g. ``"700.HK"``"""
    id: str
    """Internal record ID"""
    desc: str
    """Human-readable description, e.g. ``"每股派息 5.3 HKD"``"""
    record_date: str
    """Record / book-close date"""
    ex_date: str
    """Ex-dividend date"""
    payment_date: str
    """Payment date"""


class DividendList:
    """Dividend history response."""

    list: list[DividendItem]
    """List of dividend events"""


class RatingEvaluate:
    """Analyst rating distribution counts."""

    buy: int
    """Number of Buy ratings"""
    over: int
    """Number of Strong Buy / Outperform ratings"""
    hold: int
    """Number of Hold ratings"""
    under: int
    """Number of Underperform ratings"""
    sell: int
    """Number of Sell ratings"""
    no_opinion: int
    """Number of No Opinion ratings"""
    total: int
    """Total analyst count"""
    start_date: str
    """Window start (unix timestamp string)"""
    end_date: str
    """Window end (unix timestamp string)"""


class RatingTarget:
    """Analyst target price range."""

    highest_price: str
    """Highest price target"""
    lowest_price: str
    """Lowest price target"""
    prev_close: str
    """Previous close price"""
    start_date: str
    """Window start"""
    end_date: str
    """Window end"""


class InstitutionRatingLatest:
    """Latest analyst rating snapshot."""

    evaluate: RatingEvaluate
    """Rating distribution counts"""
    target: RatingTarget
    """Target price range"""
    industry_id: int
    """Industry classification ID"""
    industry_name: str
    """Industry name"""
    industry_rank: int
    """Rank within the industry (1 = highest)"""
    industry_total: int
    """Total securities in the industry"""
    industry_mean: int
    """Mean analyst count in the industry"""
    industry_median: int
    """Median analyst count in the industry"""


class RatingSummaryEvaluate:
    """Simplified rating distribution for consensus summary."""

    buy: int
    """Number of Buy ratings"""
    date: str
    """Date of the update"""
    hold: int
    """Number of Hold ratings"""
    sell: int
    """Number of Sell ratings"""
    strong_buy: int
    """Number of Strong Buy ratings"""
    under: int
    """Number of Underperform ratings"""


class InstitutionRecommend:
    """Institutional analyst recommendation."""

    class Unknown(InstitutionRecommend): ...
    """Unknown"""
    class StrongBuy(InstitutionRecommend): ...
    """Strong buy"""
    class Buy(InstitutionRecommend): ...
    """Buy"""
    class Hold(InstitutionRecommend): ...
    """Hold"""
    class Sell(InstitutionRecommend): ...
    """Sell"""
    class StrongSell(InstitutionRecommend): ...
    """Strong sell"""
    class Underperform(InstitutionRecommend): ...
    """Underperform"""
    class NoOpinion(InstitutionRecommend): ...
    """No opinion"""


class InstitutionRatingSummary:
    """Analyst consensus summary."""

    ccy_symbol: str
    """Currency symbol, e.g. ``"HK$"``"""
    change: str
    """Change vs previous period"""
    evaluate: RatingSummaryEvaluate
    """Simplified rating distribution"""
    recommend: InstitutionRecommend
    """Consensus recommendation"""
    target: str
    """Consensus target price"""
    updated_at: str
    """Last updated display string"""


class InstitutionRating:
    """Combined analyst rating response (latest + consensus summary)."""

    latest: InstitutionRatingLatest
    """Latest rating snapshot"""
    summary: InstitutionRatingSummary
    """Consensus summary"""


class InstitutionRatingDetailEvaluateItem:
    """One weekly rating distribution snapshot."""

    buy: int
    """Number of Buy ratings"""
    date: str
    """Date in ``"2021/05/14"`` format"""
    hold: int
    """Number of Hold ratings"""
    sell: int
    """Number of Sell ratings"""
    strong_buy: int
    """Number of Strong Buy / Outperform ratings"""
    no_opinion: int
    """Number of No Opinion ratings"""
    under: int
    """Number of Underperform ratings"""


class InstitutionRatingDetailEvaluate:
    """Historical rating distribution time-series."""

    list: list[InstitutionRatingDetailEvaluateItem]
    """Weekly rating distribution snapshots"""


class InstitutionRatingDetailTargetItem:
    """One weekly target price snapshot."""

    avg_target: str
    """Average target price"""
    date: str
    """Date string"""
    max_target: str
    """Highest target price"""
    min_target: str
    """Lowest target price"""
    meet: bool
    """Whether the stock price reached the target"""
    price: str
    """Actual stock price at this date"""
    timestamp: str
    """Unix timestamp string"""


class InstitutionRatingDetailTarget:
    """Historical target price time-series."""

    data_percent: str | None
    """Prediction accuracy ratio, e.g. ``"0.9934"`` (may be ``None``)"""
    prediction_accuracy: str
    """Overall prediction accuracy percentage"""
    updated_at: str
    """Last updated display string"""
    list: list[InstitutionRatingDetailTargetItem]
    """Weekly target price snapshots"""


class InstitutionRatingDetail:
    """Historical analyst rating detail response."""

    ccy_symbol: str
    """Currency symbol"""
    evaluate: InstitutionRatingDetailEvaluate
    """Historical rating distribution time-series"""
    target: InstitutionRatingDetailTarget
    """Historical target price time-series"""


class ForecastEpsItem:
    """One EPS forecast snapshot."""

    forecast_eps_median: str
    """Median EPS estimate"""
    forecast_eps_mean: str
    """Mean EPS estimate"""
    forecast_eps_lowest: str
    """Lowest EPS estimate"""
    forecast_eps_highest: str
    """Highest EPS estimate"""
    institution_total: int
    """Total number of forecasting institutions"""
    institution_up: int
    """Institutions that raised their estimate"""
    institution_down: int
    """Institutions that lowered their estimate"""
    forecast_start_date: datetime
    """Forecast window start"""
    forecast_end_date: datetime
    """Forecast window end"""


class ForecastEps:
    """EPS forecast response."""

    items: list[ForecastEpsItem]
    """EPS forecast snapshots"""


class ConsensusDetail:
    """Consensus estimate for one financial metric."""

    key: str
    """Metric key, e.g. ``"revenue"``"""
    name: str
    """Display name"""
    description: str
    """Metric description"""
    actual: str
    """Actual reported value (empty if not yet released)"""
    estimate: str
    """Consensus estimate value"""
    comp_value: str
    """Actual minus estimate"""
    comp_desc: str
    """Beat/miss description"""
    comp: str
    """Comparison result code"""
    is_released: bool
    """Whether actual results have been published"""


class ConsensusReport:
    """Consensus report for one fiscal period."""

    fiscal_year: int
    """Fiscal year, e.g. ``2025``"""
    fiscal_period: str
    """Fiscal period code"""
    period_text: str
    """Human-readable period label, e.g. ``"Q4 FY2025"``"""
    details: list[ConsensusDetail]
    """Per-metric consensus details"""


class FinancialConsensus:
    """Financial consensus estimates response."""

    list: list[ConsensusReport]
    """Per-period consensus reports"""
    current_index: int
    """Index of the most recently released period"""
    currency: str
    """Reporting currency"""
    opt_periods: list[str]
    """Available period types"""
    current_period: str
    """Currently returned period type"""


class ValuationPoint:
    """One valuation data point."""

    timestamp: datetime
    """Date of the data point"""
    value: str
    """Metric value"""


class ValuationMetricData:
    """Historical time-series for one valuation metric."""

    desc: str
    """Human-readable description with current value and percentile"""
    high: str
    """Upper bound of the fair-value band (not the period maximum; the series can rise above it)"""
    low: str
    """Lower bound of the fair-value band (not the period minimum; the series can fall below it)"""
    median: str
    """Historical median"""
    list: list[ValuationPoint]
    """Historical data points"""


class ValuationMetricsData:
    """Container for valuation metrics."""

    pe: ValuationMetricData | None
    """Price-to-Earnings ratio history"""
    pb: ValuationMetricData | None
    """Price-to-Book ratio history"""
    ps: ValuationMetricData | None
    """Price-to-Sales ratio history"""
    dvd_yld: ValuationMetricData | None
    """Dividend yield history"""


class ValuationData:
    """Valuation metrics response."""

    metrics: ValuationMetricsData
    """Valuation metrics (PE / PB / PS / dividend yield)"""


class ValuationHistoryMetric:
    """Historical data for one valuation metric."""

    desc: str
    """Human-readable description"""
    high: str
    """Upper bound of the fair-value band (not the period maximum; the series can rise above it)"""
    low: str
    """Lower bound of the fair-value band (not the period minimum; the series can fall below it)"""
    median: str
    """Historical median over the period"""
    list: list[ValuationPoint]
    """Historical data points"""


class ValuationHistoryMetrics:
    """Historical valuation metrics container."""

    pe: ValuationHistoryMetric | None
    """Price-to-Earnings history"""
    pb: ValuationHistoryMetric | None
    """Price-to-Book history"""
    ps: ValuationHistoryMetric | None
    """Price-to-Sales history"""


class ValuationHistoryData:
    """Historical valuation data container."""

    metrics: ValuationHistoryMetrics
    """Historical metrics"""


class ValuationHistoryResponse:
    """Historical valuation response."""

    history: ValuationHistoryData
    """Historical valuation data"""


class IndustryValuationHistory:
    """Historical valuation snapshot for one peer security."""

    date: str
    """Unix timestamp string"""
    pe: str
    """Price-to-Earnings ratio"""
    pb: str
    """Price-to-Book ratio"""
    ps: str
    """Price-to-Sales ratio"""


class IndustryValuationItem:
    """Valuation data for one peer security."""

    symbol: str
    """Security symbol"""
    name: str
    """Company name"""
    currency: str
    """Reporting currency"""
    assets: str
    """Total assets"""
    bps: str
    """Book value per share"""
    eps: str
    """Earnings per share"""
    dps: str
    """Dividends per share"""
    div_yld: str
    """Dividend yield"""
    div_payout_ratio: str
    """Dividend payout ratio"""
    five_y_avg_dps: str
    """5-year average dividends per share"""
    pe: str
    """Current PE ratio"""
    history: list[IndustryValuationHistory]
    """Historical PE/PB/PS snapshots"""


class IndustryValuationList:
    """Industry peer valuation comparison response."""

    list: list[IndustryValuationItem]
    """List of peer securities with valuation data"""


class ValuationDist:
    """
    Distribution statistics for one valuation metric.

    Deprecated: the industry valuation distribution API is being taken offline; this will be removed in the next major version.
    """

    low: str
    """Minimum value in the industry"""
    high: str
    """Maximum value in the industry"""
    median: str
    """Median value in the industry"""
    value: str
    """Current value of the queried security"""
    ranking: str
    """Percentile ranking (0–1 range)"""
    rank_index: str
    """Ordinal rank index"""
    rank_total: str
    """Total securities in the industry"""


class IndustryValuationDist:
    """
    Industry valuation distribution response.

    Deprecated: the industry valuation distribution API is being taken offline; this will be removed in the next major version.
    """

    pe: ValuationDist | None
    """PE ratio distribution"""
    pb: ValuationDist | None
    """PB ratio distribution"""
    ps: ValuationDist | None
    """PS ratio distribution"""


class CompanyOverview:
    """Company overview response."""

    name: str
    """Short name, e.g. ``"腾讯控股"``"""
    company_name: str
    """Full legal name"""
    founded: str
    """Founding date"""
    listing_date: str
    """Listing date"""
    market: str
    """Primary listing market display name"""
    region: str
    """Market region code, e.g. ``"HK"``"""
    address: str
    """Registered address"""
    office_address: str
    """Principal office address"""
    website: str
    """Company website"""
    issue_price: str
    """IPO issue price"""
    shares_offered: str
    """Number of shares offered at IPO"""
    chairman: str
    """Chairman name"""
    secretary: str
    """Company secretary"""
    audit_inst: str
    """Auditing institution"""
    category: str
    """Company classification category"""
    year_end: str
    """Fiscal year end"""
    employees: str
    """Number of employees (returned as a string by the API, e.g. "10000")"""
    phone: str
    """Phone number"""
    fax: str
    """Fax number"""
    email: str
    """Investor relations email"""
    legal_repr: str
    """Legal representative"""
    manager: str
    """CEO / Managing Director"""
    ticker: str
    """Exchange ticker code"""
    icon: str
    """Logo icon URL"""
    profile: str
    """Business profile / description"""
    sector: int
    """Industry sector code"""


class Professional:
    """One executive / board member."""

    id: str
    """Internal wiki person ID"""
    name: str
    """Full name"""
    name_zhcn: str
    """Full name in Simplified Chinese"""
    name_en: str
    """Full name in English"""
    title: str
    """Job title"""
    biography: str
    """Biography text"""
    photo: str
    """Photo URL"""
    wiki_url: str
    """Wiki profile URL"""


class ExecutiveGroup:
    """Executives for one security."""

    symbol: Optional[str]
    """Security symbol (``None`` when the server omits it)"""
    forward_url: str
    """Link to company wiki page"""
    total: int
    """Total number of executives"""
    professionals: list[Professional]
    """Individual executive entries"""


class ExecutiveList:
    """Executive list response."""

    professional_list: list[ExecutiveGroup]
    """Groups of executives per security"""


class ShareholderStock:
    """A security in an institutional shareholder's cross-holdings."""

    symbol: str
    """Security symbol of the cross-held stock"""
    code: str
    """Ticker code"""
    market: str
    """Market"""
    chg: str
    """Day change percentage"""


class Shareholder:
    """One major shareholder."""

    shareholder_id: str
    """Internal shareholder ID"""
    shareholder_name: str
    """Shareholder name"""
    institution_type: str
    """Institution type"""
    percent_of_shares: str
    """Percentage of shares held"""
    shares_changed: str
    """Change in shares held"""
    report_date: str
    """Most recent filing date"""
    stocks: list[ShareholderStock]
    """Other securities held by this shareholder (cross-holdings)"""


class ShareholderList:
    """Shareholder list response."""

    shareholder_list: list[Shareholder]
    """List of major shareholders"""
    forward_url: str
    """Link to full shareholder page"""
    total: int
    """Total number returned"""


class FundHolder:
    """A fund or ETF that holds the queried security."""

    code: str
    """Fund/ETF ticker code"""
    symbol: str
    """Fund/ETF symbol"""
    currency: str
    """Reporting currency"""
    name: str
    """Fund/ETF full name"""
    position_ratio: str
    """Position ratio percentage string"""
    report_date: str
    """Report date"""


class FundHolders:
    """Fund/ETF holders response."""

    lists: list[FundHolder]
    """Funds and ETFs holding the queried security"""


class CorpActionLive:
    """Live stream associated with a corporate action."""

    id: str
    """Live stream ID"""
    status: str
    """Status: ``"1"``=preview, ``"2"``=live, ``"3"``=ended, ``"4"``=replay"""
    started_at: str
    """Start time"""
    name: str
    """Stream title"""
    icon: str
    """Icon URL"""


class CorpActionItem:
    """One corporate action event."""

    id: str
    """Internal event ID"""
    date: str
    """Date in YYYYMMDD format"""
    date_str: str
    """Short display date"""
    date_type: str
    """Date type label"""
    date_zone: str
    """Time zone description"""
    act_type: str
    """Event category"""
    act_desc: str
    """Human-readable event description"""
    action: str
    """Machine-readable action code"""
    recent: bool
    """Whether this is a recent event"""
    is_delay: bool
    """Whether publication was delayed"""
    delay_content: str
    """Delay announcement content"""
    live: CorpActionLive | None
    """Associated live stream (if any)"""


class CorpActions:
    """Corporate actions response."""

    items: list[CorpActionItem]
    """Corporate action events"""


class InvestSecurity:
    """A security in which the company has an investment stake."""

    company_id: str
    """Internal company ID"""
    company_name: str
    """Company name"""
    company_name_en: str
    """Company name in English"""
    company_name_zhcn: str
    """Company name in Simplified Chinese"""
    symbol: str
    """Security symbol"""
    currency: str
    """Reporting currency"""
    percent_of_shares: str
    """Percentage of shares held"""
    shares_rank: str
    """Shareholder rank"""
    shares_value: str
    """Market value of the holding"""


class InvestRelations:
    """Investor relations response."""

    forward_url: str
    """Link to investor relations page"""
    invest_securities: list[InvestSecurity]
    """Securities in which the company has a stake"""


class OperatingIndicator:
    """One financial indicator from an operating report."""

    field_name: str
    """Field name key, e.g. ``"operating_revenue"``"""
    indicator_name: str
    """Display name"""
    indicator_value: str
    """Formatted value, e.g. ``"8217 亿"``"""
    yoy: str
    """Year-over-year change as decimal string"""


class OperatingFinancial:
    """Key financial metrics from an operating report."""

    code: str
    """Ticker code"""
    symbol: str
    """Symbol in CODE.MARKET format (e.g. ``AAPL.US``)"""
    currency: str
    """Reporting currency"""
    name: str
    """Company name"""
    region: str
    """Market region"""
    report: str
    """Report period code"""
    indicators: list[OperatingIndicator]
    """Financial indicators"""


class OperatingItem:
    """One operating summary report (annual / quarterly)."""

    id: str
    """Internal report ID"""
    report: str
    """Report period code, e.g. ``"af"`` (annual)"""
    title: str
    """Report title"""
    txt: str
    """Management discussion text"""
    latest: bool
    """Whether this is the most recent report"""
    web_url: str
    """URL to the full community report page"""
    financial: OperatingFinancial
    """Key financial metrics"""


class OperatingList:
    """Operating metrics response."""

    list: list[OperatingItem]
    """Operating summary reports"""


class RecentBuybacks:
    """TTM (trailing twelve months) buyback summary."""

    currency: str
    """Reporting currency"""
    net_buyback_ttm: str
    """Net buyback amount TTM"""
    net_buyback_yield_ttm: str
    """Net buyback yield TTM"""


class BuybackHistoryItem:
    """Historical annual buyback data item."""

    fiscal_year: str
    """Fiscal year label, e.g. ``"FY2024"``"""
    fiscal_year_range: str
    """Fiscal year date range string"""
    net_buyback: str
    """Net buyback amount"""
    net_buyback_yield: str
    """Net buyback yield"""
    net_buyback_growth_rate: str
    """Year-over-year net buyback growth rate"""
    currency: str
    """Reporting currency"""


class BuybackRatios:
    """Buyback payout and cash-flow ratios."""

    net_buyback_payout_ratio: str
    """Net buyback payout ratio"""
    net_buyback_to_cashflow_ratio: str
    """Net buyback to free cash-flow ratio"""


class BuybackData:
    """Response for :meth:`FundamentalContext.buyback`."""

    recent_buybacks: "RecentBuybacks | None"
    """Most recent TTM buyback summary"""
    buyback_history: list[BuybackHistoryItem]
    """Historical annual buyback data"""
    buyback_ratios: list[BuybackRatios]
    """Buyback payout and cash-flow ratios"""


class StockRatings:
    """
    Response for :meth:`FundamentalContext.ratings`.

    The ``ratings_json`` field contains the full nested ratings structure as a
    JSON string (too complex to type fully).
    """

    style_txt_name: str
    """Style display name"""
    scale_txt_name: str
    """Scale display name"""
    report_period_txt: str
    """Report period display text"""
    multi_score: Optional[float]
    """Composite score (``None`` when not rated)"""
    multi_letter: str
    """Composite score letter grade"""
    multi_score_change: int
    """Score change vs previous period"""
    industry_name: str
    """Industry name"""
    industry_rank: Optional[int]
    """Industry rank (``None`` when unavailable)"""
    ratings_json: str
    """Full ratings array as a JSON string"""


class FinancialReportKind:
    """Financial report kind."""

    class IncomeStatement(FinancialReportKind): ...
    """Income statement (IS)"""
    class BalanceSheet(FinancialReportKind): ...
    """Balance sheet (BS)"""
    class CashFlow(FinancialReportKind): ...
    """Cash flow statement (CF)"""
    class All(FinancialReportKind): ...
    """All statements (default)"""


class FinancialStatementKind:
    """Financial statement kind.

    Unlike :class:`FinancialReportKind` there is no ``All``: the statements
    endpoint needs one specific statement per request and returns an empty
    list for ``ALL``.
    """

    class IncomeStatement(FinancialStatementKind): ...
    """Income statement (IS)"""
    class BalanceSheet(FinancialStatementKind): ...
    """Balance sheet (BS)"""
    class CashFlow(FinancialStatementKind): ...
    """Cash flow statement (CF)"""


class FinancialReportPeriod:
    """Financial report period type."""

    class Annual(FinancialReportPeriod): ...
    """Annual report (af)"""
    class SemiAnnual(FinancialReportPeriod): ...
    """Semi-annual report (saf)"""
    class Q1(FinancialReportPeriod): ...
    """Q1 report"""
    class Q2(FinancialReportPeriod): ...
    """Q2 report"""
    class Q3(FinancialReportPeriod): ...
    """Q3 report"""
    class QuarterlyFull(FinancialReportPeriod): ...
    """Full quarterly report (qf)"""
    class ThreeQ(FinancialReportPeriod): ...
    """Three-quarter report (3q, first three quarters)"""


class FundamentalContext:
    """
    Fundamental data context.

    Provides access to financial reports, analyst ratings, dividends,
    valuation metrics, company overview, and more.

    Examples:
        ::

            from longbridge.openapi import Config, FundamentalContext, FinancialReportKind

            config = Config.from_env()
            ctx = FundamentalContext(config)

            overview = ctx.company("700.HK")
            print(overview.name, overview.employees)

            dividends = ctx.dividend("700.HK")
            for d in dividends.list:
                print(d.desc, d.payment_date)
    """

    def __init__(self, config: "Config") -> None:
        """Create a FundamentalContext."""
        ...

    def financial_report(
        self,
        symbol: str,
        kind: "FinancialReportKind" = ...,
        period: "FinancialReportPeriod | None" = None,
    ) -> "FinancialReports":
        """
        Get financial reports.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            kind: Report kind (default ``All``)
            period: Report period (``None`` means not specified)

        Returns:
            Financial reports response
        """
        ...

    def institution_rating(self, symbol: str) -> "InstitutionRating":
        """
        Get analyst ratings (latest snapshot + consensus summary).

        Args:
            symbol: Security symbol

        Returns:
            Combined analyst rating response
        """
        ...

    def institution_rating_detail(self, symbol: str) -> "InstitutionRatingDetail":
        """Get historical analyst rating details."""
        ...

    def dividend(self, symbol: str) -> "DividendList":
        """Get dividend history."""
        ...

    def dividend_detail(self, symbol: str) -> "DividendList":
        """Get detailed dividend information."""
        ...

    def forecast_eps(self, symbol: str) -> "ForecastEps":
        """Get EPS forecasts."""
        ...

    def consensus(self, symbol: str) -> "FinancialConsensus":
        """Get financial consensus estimates."""
        ...

    def valuation(self, symbol: str) -> "ValuationData":
        """Get valuation metrics (PE / PB / PS / dividend yield)."""
        ...

    def valuation_history(self, symbol: str) -> "ValuationHistoryResponse":
        """Get historical valuation data."""
        ...

    def industry_valuation(self, symbol: str) -> "IndustryValuationList":
        """Get industry peer valuation comparison."""
        ...

    def industry_valuation_dist(self, symbol: str) -> "IndustryValuationDist":
        """
        Get industry valuation distribution.

        Deprecated: the industry valuation distribution API is being taken offline; this will be removed in the next major version. Calling it emits a ``DeprecationWarning``.
        """
        ...

    def company(self, symbol: str) -> "CompanyOverview":
        """Get company overview."""
        ...

    def executive(self, symbol: str) -> "ExecutiveList":
        """Get executive and board member information."""
        ...

    def shareholder(self, symbol: str) -> "ShareholderList":
        """Get major shareholders."""
        ...

    def fund_holder(self, symbol: str) -> "FundHolders":
        """Get funds and ETFs that hold the security."""
        ...

    def corp_action(self, symbol: str) -> "CorpActions":
        """Get corporate actions (dividends, splits, buybacks, etc.)."""
        ...

    def invest_relation(self, symbol: str) -> "InvestRelations":
        """Get investor relations / investment holdings."""
        ...

    def operating(self, symbol: str) -> "OperatingList":
        """Get operating metrics and financial report summaries."""
        ...

    def buyback(self, symbol: str) -> "BuybackData":
        """
        Get buyback data for a security.

        Args:
            symbol: Security symbol, e.g. ``"AAPL.US"``

        Returns:
            :class:`BuybackData`
        """
        ...

    # TODO: temporarily disabled — endpoint not yet open (/v1/quote/ratings)
    # def ratings(self, symbol: str) -> "StockRatings":
    #     """
    #     Get stock ratings for a security.
    #
    #     Args:
    #         symbol: Security symbol, e.g. ``"AAPL.US"``
    #
    #     Returns:
    #         :class:`StockRatings`
    #     """
    #     ...

    def shareholder_top(self, symbol: str) -> "ShareholderTopResponse":
        """
        Get ranked list of top shareholders.

        Args:
            symbol: Security symbol

        Returns:
            :class:`ShareholderTopResponse` with raw JSON data
        """
        ...

    def shareholder_detail(
        self, symbol: str, object_id: int
    ) -> "ShareholderDetailResponse":
        """
        Get holding history and detail for one shareholder.

        Args:
            symbol: Security symbol
            object_id: Shareholder object ID

        Returns:
            :class:`ShareholderDetailResponse` with raw JSON data
        """
        ...

    def valuation_comparison(
        self,
        symbol: str,
        currency: str,
        comparison_symbols: Optional[List[str]] = None,
    ) -> "ValuationComparisonResponse":
        """
        Get valuation comparison between a security and optional peers.

        Args:
            symbol: Security symbol
            currency: Currency code (e.g. ``"USD"``)
            comparison_symbols: Optional list of peer symbols

        Returns:
            :class:`ValuationComparisonResponse` with raw JSON data
        """
        ...

    def etf_asset_allocation(self, symbol: str) -> "AssetAllocationResponse":
        """
        Get ETF asset allocation (holdings / regional / asset class / industry).

        Args:
            symbol: ETF security code (e.g. ``"QQQ.US"``)

        Returns:
            :class:`AssetAllocationResponse` with allocation groups
        """
        ...

    def macroeconomic_indicators(
        self,
        country: "MacroeconomicCountry | None" = None,
        keyword: str | None = None,
        offset: int | None = None,
        limit: int | None = None,
    ) -> "MacroeconomicIndicatorListResponse":
        """
        List macroeconomic indicators.

        Args:
            country: Filter by country / region (optional)
            keyword: Filter by keyword (optional)
            offset: Pagination offset (default 0)
            limit: Page size (default 100, max 1000)

        Returns:
            :class:`MacroeconomicIndicatorListResponse`
        """
        ...

    def macroeconomic(
        self,
        indicator_code: str,
        start_date: str | None = None,
        end_date: str | None = None,
        offset: int | None = None,
        limit: int | None = None,
    ) -> "MacroeconomicResponse":
        """
        Get historical data for a macroeconomic indicator.

        Args:
            indicator_code: External vendor code from ``macroeconomic_indicators``
            start_date: Start date in ``"YYYY-MM-DD"`` format (optional)
            end_date: End date in ``"YYYY-MM-DD"`` format (optional)
            offset: Pagination offset (optional)
            limit: Max records to return (default 100, max 100)

        Returns:
            :class:`MacroeconomicResponse`
        """
        ...

    def us_company_overview(self, symbol: str) -> "USCompanyOverview":
        """Get US company overview. US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``

        Returns:
            :class:`USCompanyOverview`
        """
        ...

    def us_valuation_overview(self, symbol: str) -> "USValuationOverview":
        """Get US valuation overview. US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``

        Returns:
            :class:`USValuationOverview`
        """
        ...

    def us_financial_overview(self, symbol: str, report: str) -> "USFinancialOverview":
        """Get US financial overview (revenue, net income, EPS, cash flow). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            report: ``"annual"`` or ``"quarterly"``

        Returns:
            :class:`USFinancialOverview`
        """
        ...

    def us_financial_statement(self, symbol: str, kind: FinancialStatementKind, report: str) -> "USFinancialStatement":
        """Get US financial statement detail (IS/BS/CF). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            kind: Which statement to fetch — there is no "all statements" mode
            report: Period: ``"q1"`` (Q1), ``"qf"`` (quarterly), ``"saf"`` (semi-annual), ``"3q"`` (Q3), ``"af"`` (annual)

        Returns:
            :class:`USFinancialStatement`
        """
        ...

    def us_key_financial_metrics(self, symbol: str, report: str) -> "USKeyFinancialMetrics":
        """Get US key financial metrics (ROE, margins, debt ratio). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            report: Period: ``"q1"`` (Q1), ``"qf"`` (quarterly), ``"saf"`` (semi-annual), ``"3q"`` (Q3), ``"af"`` (annual)

        Returns:
            :class:`USKeyFinancialMetrics`
        """
        ...

    def us_analyst_consensus(self, symbol: str, report: str) -> "USAnalystConsensus":
        """Get US analyst consensus estimates (EPS, revenue forecasts). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            report: Period: ``"q1"`` (Q1), ``"qf"`` (quarterly), ``"saf"`` (semi-annual), ``"3q"`` (Q3), ``"af"`` (annual)

        Returns:
            :class:`USAnalystConsensus`
        """
        ...

    def us_etf_dividend_info(self, symbol: str) -> "USETFDividendInfo":
        """Get US ETF dividend history. US token required.

        Args:
            symbol: ETF symbol, e.g. ``"SPY.US"``

        Returns:
            :class:`USETFDividendInfo`
        """
        ...

    def us_company_dividends(self, symbol: str) -> "USCompanyDividends":
        """Get US company historical dividends. US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``

        Returns:
            :class:`USCompanyDividends`
        """
        ...

    def us_etf_files(self, symbol: str, size: Optional[int] = None) -> "USETFFilesResponse":
        """Get US ETF document list. US token required.

        Args:
            symbol: ETF symbol, e.g. ``"SPY.US"``
            size: Number of files to return; ``None`` returns all

        Returns:
            :class:`USETFFilesResponse`
        """
        ...


class AsyncFundamentalContext:
    """Async fundamental data context for use with asyncio. All I/O methods return awaitables."""

    def __init__(self, config: "Config") -> None:
        """Create an AsyncFundamentalContext."""
        ...

    def us_company_overview(self, symbol: str) -> "Awaitable[USCompanyOverview]":
        """Get US company overview. US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``

        Returns:
            Awaitable[:class:`USCompanyOverview`]
        """
        ...

    def us_valuation_overview(self, symbol: str) -> "Awaitable[USValuationOverview]":
        """Get US valuation overview. US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``

        Returns:
            Awaitable[:class:`USValuationOverview`]
        """
        ...

    def us_financial_overview(self, symbol: str, report: str) -> "Awaitable[USFinancialOverview]":
        """Get US financial overview (revenue, net income, EPS, cash flow). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            report: ``"annual"`` or ``"quarterly"``

        Returns:
            Awaitable[:class:`USFinancialOverview`]
        """
        ...

    def us_financial_statement(self, symbol: str, kind: FinancialStatementKind, report: str) -> "Awaitable[USFinancialStatement]":
        """Get US financial statement detail (IS/BS/CF). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            kind: Which statement to fetch — there is no "all statements" mode
            report: Period: ``"q1"`` (Q1), ``"qf"`` (quarterly), ``"saf"`` (semi-annual), ``"3q"`` (Q3), ``"af"`` (annual)

        Returns:
            Awaitable[:class:`USFinancialStatement`]
        """
        ...

    def us_key_financial_metrics(self, symbol: str, report: str) -> "Awaitable[USKeyFinancialMetrics]":
        """Get US key financial metrics (ROE, margins, debt ratio). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            report: Period: ``"q1"`` (Q1), ``"qf"`` (quarterly), ``"saf"`` (semi-annual), ``"3q"`` (Q3), ``"af"`` (annual)

        Returns:
            Awaitable[:class:`USKeyFinancialMetrics`]
        """
        ...

    def us_analyst_consensus(self, symbol: str, report: str) -> "Awaitable[USAnalystConsensus]":
        """Get US analyst consensus estimates (EPS, revenue forecasts). US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``
            report: Period: ``"q1"`` (Q1), ``"qf"`` (quarterly), ``"saf"`` (semi-annual), ``"3q"`` (Q3), ``"af"`` (annual)

        Returns:
            Awaitable[:class:`USAnalystConsensus`]
        """
        ...

    def us_etf_dividend_info(self, symbol: str) -> "Awaitable[USETFDividendInfo]":
        """Get US ETF dividend history. US token required.

        Args:
            symbol: ETF symbol, e.g. ``"SPY.US"``

        Returns:
            Awaitable[:class:`USETFDividendInfo`]
        """
        ...

    def us_company_dividends(self, symbol: str) -> "Awaitable[USCompanyDividends]":
        """Get US company historical dividends. US token required.

        Args:
            symbol: Symbol, e.g. ``"AAPL.US"``

        Returns:
            Awaitable[:class:`USCompanyDividends`]
        """
        ...

    def us_etf_files(self, symbol: str, size: Optional[int] = None) -> "Awaitable[USETFFilesResponse]":
        """Get US ETF document list. US token required.

        Args:
            symbol: ETF symbol, e.g. ``"SPY.US"``
            size: Number of files to return; ``None`` returns all

        Returns:
            Awaitable[:class:`USETFFilesResponse`]
        """
        ...


# ── FundamentalContext new response types ─────────────────────────

    @classmethod
    def create(cls, config: Config) -> AsyncFundamentalContext: ...

    async def buyback(self, symbol: str) -> "BuybackData":
        """
        Get buyback data for a security.

        Args:
            symbol: Security symbol, e.g. ``"AAPL.US"``

        Returns:
            :class:`BuybackData`
        """
        ...

    async def company(self, symbol: str) -> "CompanyOverview":
        """Get company overview."""
        ...

    async def consensus(self, symbol: str) -> "FinancialConsensus":
        """Get financial consensus estimates."""
        ...

    async def corp_action(self, symbol: str) -> "CorpActions":
        """Get corporate actions (dividends, splits, buybacks, etc.)."""
        ...

    async def dividend(self, symbol: str) -> "DividendList":
        """Get dividend history."""
        ...

    async def dividend_detail(self, symbol: str) -> "DividendList":
        """Get detailed dividend information."""
        ...

    async def etf_asset_allocation(self, symbol: str) -> "AssetAllocationResponse":
        """
        Get ETF asset allocation (holdings / regional / asset class / industry).

        Args:
            symbol: ETF security code (e.g. ``"QQQ.US"``)

        Returns:
            :class:`AssetAllocationResponse` with allocation groups
        """
        ...

    async def executive(self, symbol: str) -> "ExecutiveList":
        """Get executive and board member information."""
        ...

    async def financial_report(
        self,
        symbol: str,
        kind: "FinancialReportKind" = ...,
        period: "FinancialReportPeriod | None" = None,
    ) -> "FinancialReports":
        """
        Get financial reports.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            kind: Report kind (default ``All``)
            period: Report period (``None`` means not specified)

        Returns:
            Financial reports response
        """
        ...

    async def forecast_eps(self, symbol: str) -> "ForecastEps":
        """Get EPS forecasts."""
        ...

    async def fund_holder(self, symbol: str) -> "FundHolders":
        """Get funds and ETFs that hold the security."""
        ...

    async def industry_valuation(self, symbol: str) -> "IndustryValuationList":
        """Get industry peer valuation comparison."""
        ...

    async def industry_valuation_dist(self, symbol: str) -> "IndustryValuationDist":
        """
        Get industry valuation distribution.

        Deprecated: the industry valuation distribution API is being taken offline; this will be removed in the next major version. Calling it emits a ``DeprecationWarning``.
        """
        ...

    async def institution_rating(self, symbol: str) -> "InstitutionRating":
        """
        Get analyst ratings (latest snapshot + consensus summary).

        Args:
            symbol: Security symbol

        Returns:
            Combined analyst rating response
        """
        ...

    async def institution_rating_detail(self, symbol: str) -> "InstitutionRatingDetail":
        """Get historical analyst rating details."""
        ...

    async def invest_relation(self, symbol: str) -> "InvestRelations":
        """Get investor relations / investment holdings."""
        ...

    async def macroeconomic(
        self,
        indicator_code: str,
        start_date: str | None = None,
        end_date: str | None = None,
        offset: int | None = None,
        limit: int | None = None,
    ) -> "MacroeconomicResponse":
        """
        Get historical data for a macroeconomic indicator.

        Args:
            indicator_code: External vendor code from ``macroeconomic_indicators``
            start_date: Start date in ``"YYYY-MM-DD"`` format (optional)
            end_date: End date in ``"YYYY-MM-DD"`` format (optional)
            offset: Pagination offset (optional)
            limit: Max records to return (default 100, max 100)

        Returns:
            :class:`MacroeconomicResponse`
        """
        ...

    async def macroeconomic_indicators(
        self,
        country: "MacroeconomicCountry | None" = None,
        keyword: str | None = None,
        offset: int | None = None,
        limit: int | None = None,
    ) -> "MacroeconomicIndicatorListResponse":
        """
        List macroeconomic indicators.

        Args:
            country: Filter by country / region (optional)
            keyword: Filter by keyword (optional)
            offset: Pagination offset (default 0)
            limit: Page size (default 100, max 1000)

        Returns:
            :class:`MacroeconomicIndicatorListResponse`
        """
        ...

    async def operating(self, symbol: str) -> "OperatingList":
        """Get operating metrics and financial report summaries."""
        ...

    async def shareholder(self, symbol: str) -> "ShareholderList":
        """Get major shareholders."""
        ...

    async def shareholder_detail(
        self, symbol: str, object_id: int
    ) -> "ShareholderDetailResponse":
        """
        Get holding history and detail for one shareholder.

        Args:
            symbol: Security symbol
            object_id: Shareholder object ID

        Returns:
            :class:`ShareholderDetailResponse` with raw JSON data
        """
        ...

    async def shareholder_top(self, symbol: str) -> "ShareholderTopResponse":
        """
        Get ranked list of top shareholders.

        Args:
            symbol: Security symbol

        Returns:
            :class:`ShareholderTopResponse` with raw JSON data
        """
        ...

    async def valuation(self, symbol: str) -> "ValuationData":
        """Get valuation metrics (PE / PB / PS / dividend yield)."""
        ...

    async def valuation_comparison(
        self,
        symbol: str,
        currency: str,
        comparison_symbols: Optional[List[str]] = None,
    ) -> "ValuationComparisonResponse":
        """
        Get valuation comparison between a security and optional peers.

        Args:
            symbol: Security symbol
            currency: Currency code (e.g. ``"USD"``)
            comparison_symbols: Optional list of peer symbols

        Returns:
            :class:`ValuationComparisonResponse` with raw JSON data
        """
        ...

    async def valuation_history(self, symbol: str) -> "ValuationHistoryResponse":
        """Get historical valuation data."""
        ...

class ShareholderTopResponse:
    """Top-shareholder list response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw top-shareholder data (JSON object / list)"""


class ShareholderDetailResponse:
    """Shareholder detail response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw shareholder detail data (JSON object / list)"""


class ValuationHistoryPoint:
    """One historical valuation data point."""

    date: str
    """Date (RFC 3339, converted from Unix timestamp)"""
    pe: str
    """P/E ratio"""
    pb: str
    """P/B ratio"""
    ps: str
    """P/S ratio"""


class ValuationComparisonItem:
    """One security's valuation comparison item."""

    symbol: str
    """Symbol (e.g. ``"AAPL.US"``)"""
    name: str
    """Security name"""
    currency: str
    """Currency"""
    market_value: str
    """Market capitalisation"""
    price_close: str
    """Latest closing price"""
    pe: str
    """P/E ratio"""
    pb: str
    """P/B ratio"""
    ps: str
    """P/S ratio"""
    roe: str
    """Return on equity"""
    eps: str
    """Earnings per share"""
    bps: str
    """Book value per share"""
    dps: str
    """Dividends per share"""
    div_yld: str
    """Dividend yield"""
    assets: str
    """Total assets"""
    history: List[ValuationHistoryPoint]
    """Historical valuation points"""


class ValuationComparisonResponse:
    """Valuation comparison response."""

    list: List[ValuationComparisonItem]
    """Valuation comparison items"""


class ElementType:
    """ETF asset allocation element type."""

    class Unknown(ElementType):
        """Unknown"""

    class Holdings(ElementType):
        """Holdings"""

    class Regional(ElementType):
        """Regional"""

    class AssetClass(ElementType):
        """Asset class"""

    class Industry(ElementType):
        """Industry"""


class HoldingDetail:
    """Holding detail of an ETF asset allocation element (holdings only)."""

    industry_id: str
    """Industry ID"""
    industry_name: str
    """Industry name"""
    index: str
    """Index counter ID (e.g. ``BK/US/CP99000``)"""
    index_name: str
    """Index name"""
    holding_type: str
    """Holding type (e.g. ``E`` for stock)"""
    holding_type_name: str
    """Holding type name"""


class AssetAllocationItem:
    """One element of an ETF asset allocation group."""

    name: str
    """Element name"""
    code: str
    """Security code (holdings only, e.g. ``NVDA``)"""
    position_ratio: str
    """Position ratio (e.g. ``0.0861114``)"""
    symbol: str
    """Security symbol (holdings only, e.g. ``NVDA.US``)"""
    name_locales: dict[str, str]
    """Localized names (locale → name)"""
    holding_detail: Optional[HoldingDetail]
    """Holding detail (holdings only)"""


class AssetAllocationGroup:
    """One ETF asset allocation group (grouped by element type)."""

    report_date: str
    """Report date (e.g. ``20260601``)"""
    asset_type: Type[ElementType]
    """Element type of this group"""
    lists: list[AssetAllocationItem]
    """Elements"""


class AssetAllocationResponse:
    """ETF asset allocation response."""

    info: list[AssetAllocationGroup]
    """Asset allocation groups"""


class MultiLanguageText:
    """Localized text in simplified Chinese, traditional Chinese, and English."""

    english: str
    simplified_chinese: str
    traditional_chinese: str


class MacroeconomicCountry:
    """
    Macroeconomic country / region
    """

    class HongKong(MacroeconomicCountry):
        """Hong Kong"""

    class China(MacroeconomicCountry):
        """China"""

    class UnitedStates(MacroeconomicCountry):
        """United States"""

    class EuroZone(MacroeconomicCountry):
        """Euro Zone"""

    class Japan(MacroeconomicCountry):
        """Japan"""

    class Singapore(MacroeconomicCountry):
        """Singapore"""

class MacroeconomicIndicatorListResponse:
    """
    Response for :meth:`FundamentalContext.macroeconomic_indicators`
    """

    data: List["MacroeconomicIndicator"]
    """
    Macroeconomic indicators
    """

    count: int
    """
    Total number of indicators
    """

class MacroeconomicIndicator:
    """Metadata for one macroeconomic indicator."""

    indicator_code: str
    """External vendor code (input to macroeconomic)"""
    source_org: str
    country: str
    name: str
    adjustment_factor: str
    periodicity: str
    """Release periodicity (e.g. monthly / quarterly)"""
    category: str
    describe: str
    importance: int
    start_date: datetime | None
    """Start date of data coverage"""


class Macroeconomic:
    """One historical data point for a macroeconomic indicator."""

    period: str
    """Statistical period (e.g. 2024-Q1, 2024-03)"""
    release_at: datetime | None
    actual_value: str
    previous_value: str
    forecast_value: str
    revised_value: str
    next_release_at: datetime | None
    unit: str
    unit_prefix: str


class MacroeconomicResponse:
    """Response for macroeconomic."""

    info: MacroeconomicIndicator
    data: list[Macroeconomic]


# ── MarketContext ─────────────────────────────────────────────────

class MarketTimeItem:
    """Trading status for one market."""

    market: Market
    """Market"""
    trade_status: int
    """Raw market trade status code. See the market status definition for the complete code table."""
    timestamp: str
    """Current market time (unix timestamp string)"""
    delay_trade_status: int
    """Delayed-quote market trade status code"""
    delay_timestamp: str
    """Delayed-quote market time (unix timestamp string)"""
    sub_status: int
    """Sub-status code"""
    delay_sub_status: int
    """Delayed-quote sub-status code"""


class MarketStatusResponse:
    """Market trading status response."""

    market_time: list[MarketTimeItem]
    """Per-market trading status items"""


class BrokerHoldingEntry:
    """One broker entry in a top-holding list."""

    name: str
    """Broker name"""
    parti_number: str
    """Participant number / broker code"""
    chg: str
    """Net change in shares held"""
    strong: bool
    """Whether this is a strengthening broker"""


class BrokerHoldingTop:
    """Top broker holdings response."""

    buy: list[BrokerHoldingEntry]
    """Top buying brokers"""
    sell: list[BrokerHoldingEntry]
    """Top selling brokers"""
    updated_at: str
    """Last updated string"""


class BrokerHoldingChanges:
    """Broker holding changes over multiple periods."""

    value: str
    """Current value"""
    chg_1: str
    """1-day change"""
    chg_5: str
    """5-day change"""
    chg_20: str
    """20-day change"""
    chg_60: str
    """60-day change"""


class BrokerHoldingDetailItem:
    """One broker's full holding detail."""

    name: str
    """Broker name"""
    parti_number: str
    """Participant number"""
    ratio: BrokerHoldingChanges
    """Holding ratio changes over various periods"""
    shares: BrokerHoldingChanges
    """Share count changes over various periods"""
    strong: bool
    """Whether this is a strengthening broker"""


class BrokerHoldingDetail:
    """Full broker holding detail response."""

    list: list[BrokerHoldingDetailItem]
    """Full broker list"""
    updated_at: str
    """Last updated string"""


class BrokerHoldingDailyItem:
    """One day's broker holding record."""

    date: str
    """Date in ``"2026.05.05"`` format"""
    holding: str
    """Total shares held"""
    ratio: str
    """Holding ratio"""
    chg: str
    """Daily change"""


class BrokerHoldingDailyHistory:
    """Daily broker holding history response."""

    list: list[BrokerHoldingDailyItem]
    """Daily records"""


class AhPremiumKline:
    """One A/H premium data point."""

    aprice: str
    """A-share price"""
    apreclose: str
    """A-share previous close"""
    hprice: str
    """H-share price"""
    hpreclose: str
    """H-share previous close"""
    currency_rate: str
    """CNY/HKD exchange rate"""
    ahpremium_rate: str
    """A/H premium rate (negative = H-share at premium)"""
    price_spread: str
    """Price spread"""
    timestamp: datetime
    """Data point timestamp"""


class AhPremiumKlines:
    """A/H premium K-line response."""

    klines: list[AhPremiumKline]
    """K-line data points"""


class AhPremiumIntraday:
    """A/H premium intraday response."""

    klines: list[AhPremiumKline]
    """Intraday data points"""


class TradePriceLevel:
    """Trade volume at one price level."""

    buy_amount: str
    """Buy volume at this price"""
    neutral_amount: str
    """Neutral (unknown direction) volume"""
    price: str
    """Price level"""
    sell_amount: str
    """Sell volume at this price"""


class TradeStatistics:
    """Summary trade statistics."""

    avgprice: str
    """Volume-weighted average price"""
    buy: str
    """Total buy volume (shares)"""
    neutral: str
    """Total neutral / unknown-direction volume"""
    preclose: str
    """Previous close price"""
    sell: str
    """Total sell volume (shares)"""
    timestamp: str
    """Data timestamp (unix timestamp string)"""
    total_amount: str
    """Total trading volume (shares)"""
    trade_date: list[str]
    """Unix timestamps for the last 5 trading days"""
    trades_count: str
    """Total number of trades"""


class TradeStatsResponse:
    """Trade statistics response."""

    statistics: TradeStatistics
    """Summary statistics"""
    trades: list[TradePriceLevel]
    """Per-price-level breakdown"""


class AnomalyItem:
    """One market anomaly event."""

    symbol: str
    """Security symbol"""
    name: str
    """Security name"""
    alert_name: str
    """Anomaly type name, e.g. ``"大宗交易"``"""
    alert_time: int
    """Time of the anomaly (unix timestamp in milliseconds)"""
    change_values: list[str]
    """Change value strings"""
    emotion: int
    """Sentiment direction: 1=positive/up, 2=negative/down"""


class AnomalyResponse:
    """Market anomaly response."""

    all_off: bool
    """Whether anomaly alerts are globally disabled"""
    changes: list[AnomalyItem]
    """List of market anomaly events"""


class ConstituentStock:
    """One constituent stock of an index."""

    symbol: str
    """Security symbol"""
    name: str
    """Security name"""
    last_done: str
    """Latest price"""
    prev_close: str
    """Previous close"""
    inflow: str
    """Net capital inflow today"""
    balance: str
    """Turnover amount"""
    amount: str
    """Trading volume (shares)"""
    total_shares: str
    """Total shares outstanding"""
    tags: list[str]
    """Tags, e.g. ``["领涨龙头"]``"""
    intro: str
    """Brief description"""
    market: str
    """Market, e.g. ``"HK"``"""
    circulating_shares: str
    """Circulating shares"""
    delay: bool
    """Whether this is a delayed quote"""
    chg: str
    """Day change percentage"""
    trade_status: int
    """Raw trade status code"""


class IndexConstituents:
    """Index constituents response."""

    fall_num: int
    """Number of constituent stocks that fell today"""
    flat_num: int
    """Number of constituent stocks unchanged today"""
    rise_num: int
    """Number of constituent stocks that rose today"""
    stocks: list[ConstituentStock]
    """Constituent stock details"""


class BrokerHoldingPeriod:
    """Broker holding lookback period."""

    class Rct1(BrokerHoldingPeriod): ...
    """1-day change"""
    class Rct5(BrokerHoldingPeriod): ...
    """5-day change"""
    class Rct20(BrokerHoldingPeriod): ...
    """20-day change"""
    class Rct60(BrokerHoldingPeriod): ...
    """60-day change"""


class AhPremiumPeriod:
    """A/H premium K-line period."""

    class Min1(AhPremiumPeriod): ...
    """1-minute"""
    class Min5(AhPremiumPeriod): ...
    """5-minute"""
    class Min15(AhPremiumPeriod): ...
    """15-minute"""
    class Min30(AhPremiumPeriod): ...
    """30-minute"""
    class Min60(AhPremiumPeriod): ...
    """60-minute"""
    class Day(AhPremiumPeriod): ...
    """Daily (default)"""
    class Week(AhPremiumPeriod): ...
    """Weekly"""
    class Month(AhPremiumPeriod): ...
    """Monthly"""
    class Year(AhPremiumPeriod): ...
    """Yearly"""


class MarketContext:
    """
    Market data context.

    Provides broker holdings, A/H premium, trade statistics,
    market anomaly alerts, and index constituents.

    Examples:
        ::

            from longbridge.openapi import Config, MarketContext

            config = Config.from_env()
            ctx = MarketContext(config)
            status = ctx.market_status()
            for item in status.market_time:
                print(item.market, item.trade_status)
    """

    def __init__(self, config: "Config") -> None:
        """Create a MarketContext."""
        ...

    def market_status(self) -> "MarketStatusResponse":
        """Get current trading status for all markets."""
        ...

    def broker_holding(
        self,
        symbol: str,
        period: "BrokerHoldingPeriod" = ...,
    ) -> "BrokerHoldingTop":
        """
        Get top broker holdings (buy/sell leaders) for a security.

        Args:
            symbol: Security symbol
            period: Lookback period (default ``Rct1``)
        """
        ...

    def broker_holding_detail(self, symbol: str) -> "BrokerHoldingDetail":
        """Get full broker holding details for a security."""
        ...

    def broker_holding_daily(
        self, symbol: str, broker_id: str
    ) -> "BrokerHoldingDailyHistory":
        """
        Get daily holding history for a specific broker.

        Args:
            symbol: Security symbol
            broker_id: Broker participant number, e.g. ``"B01451"``
        """
        ...

    def ah_premium(
        self,
        symbol: str,
        period: "AhPremiumPeriod" = ...,
        count: int = 100,
    ) -> "AhPremiumKlines":
        """
        Get A/H premium K-line data for a dual-listed security.

        Args:
            symbol: H-share symbol, e.g. ``"2318.HK"``
            period: K-line period (default ``Day``)
            count: Number of K-lines to return
        """
        ...

    def ah_premium_intraday(self, symbol: str) -> "AhPremiumIntraday":
        """Get A/H premium intraday data for a dual-listed security."""
        ...

    def trade_stats(self, symbol: str) -> "TradeStatsResponse":
        """Get buy/sell/neutral trade statistics for a security."""
        ...

    def anomaly(self, market: str) -> "AnomalyResponse":
        """
        Get market anomaly alerts (unusual price/volume events).

        Args:
            market: Market code: ``"HK"``, ``"US"``, ``"CN"``, ``"SG"``
        """
        ...

    def constituent(self, symbol: str) -> "IndexConstituents":
        """
        Get constituent stocks for an index.

        Args:
            symbol: Index symbol, e.g. ``"HSI.HK"``
        """
        ...

    def top_movers(
        self,
        markets: List[str],
        sort: int = 0,
        date: Optional[str] = None,
        limit: int = 20,
    ) -> "TopMoversResponse":
        """
        Get top movers (stocks with unusual price movements) across one or more markets.

        Args:
            markets: List of market codes, e.g. ``["HK", "US"]``
            sort: Sort order (0=ascending, 1=descending)
            date: Optional date filter (``"YYYY-MM-DD"``)
            limit: Max records to return

        Returns:
            :class:`TopMoversResponse` with raw JSON data
        """
        ...

    def rank_categories(self) -> "RankCategoriesResponse":
        """
        Get all available rank category keys and labels.

        Returns:
            :class:`RankCategoriesResponse` with typed categories
        """
        ...

    def rank_list(
        self, key: str, need_article: bool = False
    ) -> "RankListResponse":
        """
        Get a ranked list of securities for the given category key.

        Args:
            key: Category key from :meth:`rank_categories`
            need_article: Whether to include article content

        Returns:
            :class:`RankListResponse` with raw JSON data
        """
        ...


# ── MarketContext new response types ──────────────────────────────


class AsyncMarketContext:
    """
    Async market context. Create via ``AsyncMarketContext.create(config)``.
    """

    @classmethod
    def create(cls, config: Config) -> AsyncMarketContext: ...

    async def market_status(self) -> "MarketStatusResponse":
        """Get current trading status for all markets."""
        ...

    async def broker_holding(
        self,
        symbol: str,
        period: "BrokerHoldingPeriod" = ...,
    ) -> "BrokerHoldingTop":
        """
        Get top broker holdings (buy/sell leaders) for a security.

        Args:
            symbol: Security symbol
            period: Lookback period (default ``Rct1``)
        """
        ...

    async def broker_holding_detail(self, symbol: str) -> "BrokerHoldingDetail":
        """Get full broker holding details for a security."""
        ...

    async def broker_holding_daily(
        self, symbol: str, broker_id: str
    ) -> "BrokerHoldingDailyHistory":
        """
        Get daily holding history for a specific broker.

        Args:
            symbol: Security symbol
            broker_id: Broker participant number, e.g. ``"B01451"``
        """
        ...

    async def ah_premium(
        self,
        symbol: str,
        period: "AhPremiumPeriod" = ...,
        count: int = 100,
    ) -> "AhPremiumKlines":
        """
        Get A/H premium K-line data for a dual-listed security.

        Args:
            symbol: H-share symbol, e.g. ``"2318.HK"``
            period: K-line period (default ``Day``)
            count: Number of K-lines to return
        """
        ...

    async def ah_premium_intraday(self, symbol: str) -> "AhPremiumIntraday":
        """Get A/H premium intraday data for a dual-listed security."""
        ...

    async def trade_stats(self, symbol: str) -> "TradeStatsResponse":
        """Get buy/sell/neutral trade statistics for a security."""
        ...

    async def anomaly(self, market: str) -> "AnomalyResponse":
        """
        Get market anomaly alerts (unusual price/volume events).

        Args:
            market: Market code: ``"HK"``, ``"US"``, ``"CN"``, ``"SG"``
        """
        ...

    async def constituent(self, symbol: str) -> "IndexConstituents":
        """
        Get constituent stocks for an index.

        Args:
            symbol: Index symbol, e.g. ``"HSI.HK"``
        """
        ...

    async def top_movers(
        self,
        markets: List[str],
        sort: int = 0,
        date: Optional[str] = None,
        limit: int = 20,
    ) -> "TopMoversResponse":
        """
        Get top movers (stocks with unusual price movements) across one or more markets.

        Args:
            markets: List of market codes, e.g. ``["HK", "US"]``
            sort: Sort order (0=ascending, 1=descending)
            date: Optional date filter (``"YYYY-MM-DD"``)
            limit: Max records to return

        Returns:
            :class:`TopMoversResponse` with raw JSON data
        """
        ...

    async def rank_categories(self) -> "RankCategoriesResponse":
        """
        Get all available rank category keys and labels.

        Returns:
            :class:`RankCategoriesResponse` with typed categories
        """
        ...

    async def rank_list(
        self, key: str, need_article: bool = False
    ) -> "RankListResponse":
        """
        Get a ranked list of securities for the given category key.

        Args:
            key: Category key from :meth:`rank_categories`
            need_article: Whether to include article content

        Returns:
            :class:`RankListResponse` with raw JSON data
        """
        ...

class TopMoversStock:
    """Stock information within a top-movers event."""

    symbol: str
    """Symbol (e.g. ``"NVDA.US"``)"""
    code: str
    """Ticker code"""
    name: str
    """Security name"""
    full_name: str
    """Full name"""
    change: str
    """Price change (decimal ratio)"""
    last_done: str
    """Latest price"""
    market: str
    """Market code"""
    labels: List[str]
    """Labels / tags"""
    logo: str
    """Logo URL"""


class TopMoversEvent:
    """One top-movers event entry."""

    timestamp: str
    """Event time (RFC 3339)"""
    alert_reason: str
    """Alert reason description"""
    alert_type: int
    """Alert type code"""
    stock: TopMoversStock
    """Stock information"""
    post: object
    """Associated news post (raw JSON object)"""


class TopMoversResponse:
    """Top movers response."""

    events: List[TopMoversEvent]
    """Top-mover events"""
    next_params: str
    """Pagination cursor for next page (empty string means no more pages)"""


class RankSubCategory:
    """One leaf rank sub-category."""

    key: str
    """Sub-category key (e.g. ``"hot_all-us"``). Pass to :meth:`MarketContext.rank_list`."""
    name: str
    """Display name (e.g. ``"美股总热度"``)"""
    market: str
    """Market code (e.g. ``"US"``, ``"HK"``)"""


class RankCategory:
    """A top-level rank category grouping sub-categories."""

    key: str
    """Top-level key (e.g. ``"hot"``)"""
    name: str
    """Display name (e.g. ``"热度排行"``)"""
    sub_categories: List[RankSubCategory]
    """Sub-categories"""


class RankCategoriesResponse:
    """Rank categories response."""

    categories: List[RankCategory]
    """All top-level rank categories"""


class RankListItem:
    """One ranked security item."""

    symbol: str
    """Symbol (e.g. ``"MU.US"``)"""
    code: str
    """Ticker code"""
    name: str
    """Security name"""
    last_done: str
    """Latest price"""
    chg: str
    """Price change ratio"""
    change: str
    """Absolute price change"""
    inflow: str
    """Net inflow"""
    market_cap: str
    """Market cap"""
    industry: str
    """Industry name"""
    pre_post_price: str
    """Pre/post market price"""
    pre_post_chg: str
    """Pre/post market change"""
    amplitude: str
    """Amplitude"""
    five_day_chg: str
    """5-day change"""
    turnover_rate: str
    """Turnover rate"""
    volume_rate: str
    """Volume ratio"""
    pb_ttm: str
    """P/B ratio (TTM)"""


class RankListResponse:
    """Rank list response."""

    bmp: bool
    """Whether delayed / BMP data"""
    lists: List[RankListItem]
    """Ranked security items"""


# ── ScreenerContext ───────────────────────────────────────────────

class ScreenerCondition:
    """A filter condition for :meth:`ScreenerContext.screener_search` Mode B."""

    key: str
    """Indicator key without ``filter_`` prefix, e.g. ``"pettm"``, ``"roe"``, ``"macd_day"``"""
    min: str
    """Lower bound (empty string = no lower bound)"""
    max: str
    """Upper bound (empty string = no upper bound)"""
    tech_values: str
    """Technical indicator params as JSON string. Use ``"{}"`` for fundamental indicators.
    Example: ``'{"category": "goldenfork", "period": "day"}'``"""

    def __init__(
        self,
        key: str,
        min: str = "",
        max: str = "",
        tech_values: str = "{}",
    ) -> None: ...


class ScreenerRecommendStrategiesResponse:
    """Recommended screener strategies response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw recommended strategies data (JSON object / list)"""


class ScreenerUserStrategiesResponse:
    """User screener strategies response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw user strategies data (JSON object / list)"""


class ScreenerStrategyResponse:
    """Single screener strategy response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw strategy detail data (JSON object / list)"""


class ScreenerSearchResponse:
    """Screener search results response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw search results data (JSON object / list)"""


class ScreenerIndicatorsResponse:
    """Screener indicator definitions response. ``data`` is a Python dict/list from JSON."""

    data: object
    """Raw indicator definitions data (JSON object / list)"""


class ScreenerContext:
    """Stock screener context — strategies, search, and indicators."""

    def __init__(self, config: Config) -> None: ...

    def screener_recommend_strategies(self, market: str) -> ScreenerRecommendStrategiesResponse:
        """Get preset built-in screener strategies."""
        ...

    def screener_user_strategies(self, market: str) -> ScreenerUserStrategiesResponse:
        """Get the current user's saved screener strategies."""
        ...

    def screener_strategy(self, id: int) -> ScreenerStrategyResponse:
        """Get detail for one screener strategy by ID."""
        ...

    def screener_search(
        self,
        market: str,
        strategy_id: Optional[int] = None,
        conditions: List["ScreenerCondition"] = [],
        show: List[str] = [],
        page: int = 0,
        size: int = 20,
    ) -> ScreenerSearchResponse:
        """Search / screen securities using a strategy or custom conditions.

        When *strategy_id* is given (Mode A), the strategy is fetched from the AI
        endpoint and its filters are forwarded to the search request.  The
        ``market`` is taken from the strategy response.

        When *strategy_id* is ``None`` (Mode B), *conditions* must be provided as
        :class:`ScreenerCondition` objects and *market* is used directly.

        ``filter_`` is stripped from every ``items[].indicators[].key`` in the
        response before it is returned.
        """
        ...

    def screener_indicators(self) -> ScreenerIndicatorsResponse:
        """Get all available screener indicator definitions."""
        ...


class AsyncScreenerContext:
    """Async screener context for use with asyncio."""

    @classmethod
    def create(cls, config: Config) -> "AsyncScreenerContext": ...

    def screener_recommend_strategies(
        self,
        market: str,
    ) -> Awaitable[ScreenerRecommendStrategiesResponse]:
        """Get preset built-in screener strategies. Returns awaitable."""
        ...

    def screener_user_strategies(
        self,
        market: str,
    ) -> Awaitable[ScreenerUserStrategiesResponse]:
        """Get the current user's saved screener strategies. Returns awaitable."""
        ...

    def screener_strategy(
        self, id: int
    ) -> Awaitable[ScreenerStrategyResponse]:
        """Get detail for one screener strategy by ID. Returns awaitable."""
        ...

    def screener_search(
        self,
        market: str,
        strategy_id: Optional[int] = None,
        conditions: List["ScreenerCondition"] = [],
        show: List[str] = [],
        page: int = 0,
        size: int = 20,
    ) -> Awaitable[ScreenerSearchResponse]:
        """Search / screen securities using a strategy or custom conditions.
        Returns awaitable.

        When *strategy_id* is given (Mode A), the strategy is fetched from the AI
        endpoint and its filters are forwarded to the search request.  The
        ``market`` is taken from the strategy response.

        When *strategy_id* is ``None`` (Mode B), *conditions* must be provided as
        :class:`ScreenerCondition` objects and *market* is used directly.

        ``filter_`` is stripped from every ``items[].indicators[].key`` in the
        response before it is returned.
        """
        ...

    def screener_indicators(self) -> Awaitable[ScreenerIndicatorsResponse]:
        """Get all available screener indicator definitions. Returns awaitable."""
        ...


# ── CalendarContext ───────────────────────────────────────────────

class CalendarDataKv:
    """One key-value data pair in a calendar event."""

    key: str
    """Key (may be empty)"""
    value: str
    """Formatted display value"""
    value_type: str
    """Value type code, e.g. ``"estimate_eps"``"""
    value_raw: str
    """Raw numeric value"""


class CalendarEventInfo:
    """One financial calendar event."""

    symbol: str
    """Security symbol"""
    market: str
    """Market, e.g. ``"HK"``"""
    content: str
    """Event content description"""
    counter_name: str
    """Security name"""
    date_type: str
    """Date type label, e.g. ``"盘前"``"""
    date: str
    """Event date string, e.g. ``"2025.05.02"``"""
    chart_uid: str
    """Chart UID (may be empty)"""
    data_kv: list[CalendarDataKv]
    """Structured data key-value pairs"""
    event_type: str
    """Event type code, e.g. ``"financial"``"""
    datetime: str
    """Event datetime (unix timestamp string)"""
    icon: str
    """Icon URL"""
    star: int
    """Importance star rating (0–3)"""
    id: str
    """Internal event ID"""
    financial_market_time: str
    """Financial market session time string"""
    currency: str
    """Currency"""
    activity_type: str
    """Activity type code"""


class CalendarDateGroup:
    """Events for one calendar date."""

    date: str
    """Date string, e.g. ``"2025-05-02"``"""
    count: int
    """Total event count for this date"""
    infos: list[CalendarEventInfo]
    """Event details"""


class CalendarEventsResponse:
    """Finance calendar response."""

    date: str
    """Start date of the query window"""
    list: list[CalendarDateGroup]
    """Per-day event groups"""
    next_date: str
    """Pagination cursor; pass as start to fetch the next page, empty when there are no more pages"""


class CalendarCategory:
    """Calendar event category."""

    class Report(CalendarCategory): ...
    """Earnings reports"""
    class Dividend(CalendarCategory): ...
    """Dividend events"""
    class Split(CalendarCategory): ...
    """Stock splits"""
    class Ipo(CalendarCategory): ...
    """IPOs"""
    class MacroData(CalendarCategory): ...
    """Macro-economic data releases"""
    class Closed(CalendarCategory): ...
    """Market closure days"""
    class Meeting(CalendarCategory): ...
    """Shareholder / analyst meetings"""
    class Merge(CalendarCategory): ...
    """Stock consolidations / mergers"""


class CalendarPageDirection:
    """Pagination direction for ``finance_calendar`` (the ``next`` parameter)."""

    class Later(CalendarPageDirection): ...
    """Page towards later dates"""
    class Earlier(CalendarPageDirection): ...
    """Page towards earlier dates"""


class CalendarContext:
    """
    Financial calendar context.

    Examples:
        ::

            from longbridge.openapi import Config, CalendarContext, CalendarCategory

            config = Config.from_env()
            ctx = CalendarContext(config)
            resp = ctx.finance_calendar(
                CalendarCategory.Report, "2025-05-01", "2025-05-31", "HK"
            )
            for group in resp.list:
                print(group.date, group.count)
    """

    def __init__(self, config: "Config") -> None:
        """Create a CalendarContext."""
        ...

    def finance_calendar(
        self,
        category: "CalendarCategory",
        start: str,
        end: str,
        market: str | None = None,
        count: int | None = None,
        offset: int | None = None,
        next: "CalendarPageDirection | None" = None,
    ) -> "CalendarEventsResponse":
        """
        Get financial calendar events.

        Events come back grouped by date. ``count`` caps the events returned for
        *each date* (server default when omitted), and a group's ``count`` field is
        that date's total, so a group holding fewer events than its ``count`` was
        truncated: fetch the rest by calling again with ``start`` = ``end`` = that
        date and ``offset`` set to the number of events already received. The
        ``next_date`` cursor points at the next date group and moves past truncated
        dates. ``end`` is not a hard bound: the server may return later dates, so
        filter by date on the client.

        Args:
            category: Event category
            start: Start date in ``YYYY-MM-DD`` format
            end: End date in ``YYYY-MM-DD`` format
            market: Optional market filter, e.g. ``"HK"``
            count: Maximum number of events per date (server default when omitted)
            offset: Number of events to skip within a date
            next: Direction to page from the cursor
        """
        ...


# ── PortfolioContext ──────────────────────────────────────────────


class AsyncCalendarContext:
    """
    Async calendar context. Create via ``AsyncCalendarContext.create(config)``.
    """

    @classmethod
    def create(cls, config: Config) -> AsyncCalendarContext: ...

    async def finance_calendar(
        self,
        category: "CalendarCategory",
        start: str,
        end: str,
        market: str | None = None,
        count: int | None = None,
        offset: int | None = None,
        next: "CalendarPageDirection | None" = None,
    ) -> "CalendarEventsResponse":
        """
        Get financial calendar events.

        Events come back grouped by date. ``count`` caps the events returned for
        *each date* (server default when omitted), and a group's ``count`` field is
        that date's total, so a group holding fewer events than its ``count`` was
        truncated: fetch the rest by calling again with ``start`` = ``end`` = that
        date and ``offset`` set to the number of events already received. The
        ``next_date`` cursor points at the next date group and moves past truncated
        dates. ``end`` is not a hard bound: the server may return later dates, so
        filter by date on the client.

        Args:
            category: Event category
            start: Start date in ``YYYY-MM-DD`` format
            end: End date in ``YYYY-MM-DD`` format
            market: Optional market filter, e.g. ``"HK"``
            count: Maximum number of events per date (server default when omitted)
            offset: Number of events to skip within a date
            next: Direction to page from the cursor
        """
        ...

class ExchangeRate:
    """One currency exchange rate."""

    average_rate: float
    """Average rate (base_currency per other_currency)"""
    base_currency: str
    """Base currency, e.g. ``"USD"``"""
    bid_rate: float
    """Bid rate"""
    offer_rate: float
    """Offer rate"""
    other_currency: str
    """Other currency, e.g. ``"HKD"``"""


class ExchangeRates:
    """Exchange rates response."""

    exchanges: list[ExchangeRate]
    """List of exchange rates"""


class AssetType:
    """Asset class category."""

    class Unknown(AssetType): ...
    """Unknown"""
    class Stock(AssetType): ...
    """Stock"""
    class Fund(AssetType): ...
    """Fund"""
    class Crypto(AssetType): ...
    """Crypto"""


class FlowDirection:
    """Trade flow direction."""

    class Unknown(FlowDirection): ...
    """Unknown"""
    class Buy(FlowDirection): ...
    """Buy"""
    class Sell(FlowDirection): ...
    """Sell"""


class ProfitSummaryInfo:
    """P&L summary for one asset category."""

    asset_type: AssetType
    """Asset type"""
    profit_max: str
    """Security with the maximum profit"""
    profit_max_name: str
    """Name of the max-profit security"""
    loss_max: str
    """Security with the maximum loss"""
    loss_max_name: str
    """Name of the max-loss security"""


class ProfitSummaryBreakdown:
    """P&L breakdown by asset type."""

    stock: str
    """Stock P&L"""
    fund: str
    """Fund P&L"""
    crypto: str
    """Crypto P&L"""
    mmf: str
    """Money market fund P&L"""
    other: str
    """Other P&L"""
    cumulative_transaction_amount: str
    """Cumulative transaction amount"""
    trade_order_num: str
    """Total number of orders"""
    trade_stock_num: str
    """Total number of traded securities"""
    ipo: str
    """IPO P&L"""
    ipo_hit: int
    """IPO hits"""
    ipo_subscription: int
    """IPO subscriptions"""
    summary_info: list[ProfitSummaryInfo]
    """Per-category summary"""


class ProfitAnalysisSummary:
    """Account-level P&L summary."""

    currency: str
    """Account currency"""
    current_total_asset: str
    """Current total asset value"""
    start_date: str
    """Query start date"""
    end_date: str
    """Query end date"""
    start_time: str
    """Start time (unix timestamp string)"""
    end_time: str
    """End time (unix timestamp string)"""
    ending_asset_value: str
    """Ending asset value"""
    initial_asset_value: str
    """Initial asset value"""
    invest_amount: str
    """Total invested amount"""
    is_traded: bool
    """Whether any trades occurred"""
    sum_profit: str
    """Total profit/loss"""
    sum_profit_rate: str
    """Total profit/loss rate"""
    profits: ProfitSummaryBreakdown
    """Per-asset-type breakdown"""


class ProfitAnalysisItem:
    """P&L for one security."""

    name: str
    """Security name"""
    market: str
    """Market"""
    is_holding: bool
    """Whether still holding"""
    profit: str
    """Profit/loss amount"""
    profit_rate: str
    """Profit/loss rate"""
    clearance_times: int
    """Number of completed trades"""
    item_type: AssetType
    """Asset type"""
    currency: str
    """Currency"""
    symbol: str
    """Security symbol"""
    holding_period: str
    """Holding period display string"""
    security_code: str
    """Ticker code"""
    isin: str
    """ISIN (for funds)"""
    underlying_profit: str
    """Underlying stock P&L"""
    derivatives_profit: str
    """Derivatives P&L"""
    order_profit: str
    """P&L in order currency"""


class ProfitAnalysisSublist:
    """Per-security P&L breakdown."""

    start: str
    """Start time (unix timestamp string)"""
    end: str
    """End time (unix timestamp string)"""
    start_date: str
    """Start date string"""
    end_date: str
    """End date string"""
    updated_at: str
    """Last updated time"""
    updated_date: str
    """Last updated date"""
    items: list[ProfitAnalysisItem]
    """Per-security items"""


class ProfitAnalysis:
    """Combined portfolio P&L analysis response."""

    summary: ProfitAnalysisSummary
    """Account-level summary"""
    sublist: ProfitAnalysisSublist
    """Per-security breakdown"""


class ProfitDetailEntry:
    """One P&L detail line item."""

    describe: str
    """Description"""
    amount: str
    """Amount"""


class ProfitDetails:
    """Detailed P&L breakdown for one asset class."""

    holding_value: str
    """Current holding market value"""
    profit: str
    """Total profit/loss"""
    cumulative_credited_amount: str
    """Cumulative credited amount"""
    credited_details: list[ProfitDetailEntry]
    """Credit detail entries"""
    cumulative_debited_amount: str
    """Cumulative debited amount"""
    debited_details: list[ProfitDetailEntry]
    """Debit detail entries"""
    cumulative_fee_amount: str
    """Cumulative fee amount"""
    fee_details: list[ProfitDetailEntry]
    """Fee detail entries"""
    short_holding_value: str
    """Short position holding value"""
    long_holding_value: str
    """Long position holding value"""
    holding_value_at_beginning: str
    """Opening position market value at period start"""
    holding_value_at_ending: str
    """Closing position market value at period end"""


class ProfitAnalysisDetail:
    """P&L detail for one security."""

    profit: str
    """Total profit/loss"""
    underlying_details: ProfitDetails
    """Underlying stock P&L details"""
    derivative_pnl_details: ProfitDetails
    """Derivative P&L details"""
    name: str
    """Security name"""
    updated_at: str
    """Last updated time"""
    updated_date: str
    """Last updated date"""
    currency: str
    """Currency"""
    default_tag: int
    """Default detail tab: 0=underlying, 1=derivative"""
    start: int
    """Query start time (unix timestamp)"""
    end: int
    """Query end time (unix timestamp)"""
    start_date: str
    """Query start date"""
    end_date: str
    """Query end date"""


class PortfolioContext:
    """
    Portfolio analytics context.

    Examples:
        ::

            from longbridge.openapi import Config, PortfolioContext

            config = Config.from_env()
            ctx = PortfolioContext(config)
            rates = ctx.exchange_rate()
            for r in rates.exchanges:
                print(r.base_currency, r.other_currency, r.average_rate)
    """

    def __init__(self, config: "Config") -> None:
        """Create a PortfolioContext."""
        ...

    def exchange_rate(self) -> "ExchangeRates":
        """
        Get exchange rates for supported currencies.

        AP accounts only: US data-center accounts get a region error; use ``TradeContext.us_exchange_rates`` instead.
        """
        ...

    def profit_analysis(
        self,
        start: str | None = None,
        end: str | None = None,
    ) -> "ProfitAnalysis":
        """
        Get portfolio P&L analysis (summary + per-security breakdown).

        Args:
            start: Optional start date in ``YYYY-MM-DD`` format
            end: Optional end date in ``YYYY-MM-DD`` format
        """
        ...

    def profit_analysis_detail(
        self,
        symbol: str,
        start: str | None = None,
        end: str | None = None,
    ) -> "ProfitAnalysisDetail":
        """
        Get P&L detail for a specific security.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            start: Optional start date
            end: Optional end date
        """
        ...

    def profit_analysis_by_market(
        self,
        page: int = 1,
        size: int = 20,
        market: str | None = None,
        start: str | None = None,
        end: str | None = None,
        currency: str | None = None,
    ) -> "ProfitAnalysisByMarket":
        """
        Get P&L grouped by market with per-security breakdown.

        Args:
            page: Page number (1-based, default 1)
            size: Page size (default 20)
            market: Optional market filter, e.g. ``"HK"`` or ``"US"``
            start: Optional start date in ``YYYY-MM-DD`` format
            end: Optional end date in ``YYYY-MM-DD`` format
            currency: Optional currency filter
        """
        ...

    def profit_analysis_flows(
        self,
        symbol: str,
        page: int,
        size: int,
        derivative: bool,
        start: str | None = None,
        end: str | None = None,
    ) -> "ProfitAnalysisFlows":
        """
        Get paginated P&L flow records for a security.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            page: Page number (1-based)
            size: Page size
            derivative: Whether to include derivative flows
            start: Optional start date in ``YYYY-MM-DD`` format
            end: Optional end date in ``YYYY-MM-DD`` format
        """
        ...


class AsyncPortfolioContext:
    """
    Async portfolio context. Create via ``AsyncPortfolioContext.create(config)``.
    """

    @classmethod
    def create(cls, config: Config) -> AsyncPortfolioContext: ...

    async def exchange_rate(self) -> "ExchangeRates":
        """
        Get exchange rates for supported currencies.

        AP accounts only: US data-center accounts get a region error; use ``AsyncTradeContext.us_exchange_rates`` instead.
        """
        ...

    async def profit_analysis(
        self,
        start: str | None = None,
        end: str | None = None,
    ) -> "ProfitAnalysis":
        """
        Get portfolio P&L analysis (summary + per-security breakdown).

        Args:
            start: Optional start date in ``YYYY-MM-DD`` format
            end: Optional end date in ``YYYY-MM-DD`` format
        """
        ...

    async def profit_analysis_detail(
        self,
        symbol: str,
        start: str | None = None,
        end: str | None = None,
    ) -> "ProfitAnalysisDetail":
        """
        Get P&L detail for a specific security.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            start: Optional start date
            end: Optional end date
        """
        ...

    async def profit_analysis_flows(
        self,
        symbol: str,
        page: int,
        size: int,
        derivative: bool,
        start: str | None = None,
        end: str | None = None,
    ) -> "ProfitAnalysisFlows":
        """
        Get paginated P&L flow records for a security.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            page: Page number (1-based)
            size: Page size
            derivative: Whether to include derivative flows
            start: Optional start date in ``YYYY-MM-DD`` format
            end: Optional end date in ``YYYY-MM-DD`` format
        """
        ...


class ProfitAnalysisByMarketItem:
    """One security entry in a by-market P&L response."""

    code: str
    """Security symbol (ticker code)"""
    name: str
    """Security name"""
    market: str
    """Market, e.g. ``"HK"`` or ``"US"``"""
    profit: str
    """Profit/loss amount"""


class ProfitAnalysisByMarket:
    """Response for :meth:`PortfolioContext.profit_analysis_by_market`."""

    profit: str
    """Total P&L across all returned items"""
    has_more: bool
    """Whether more pages are available"""
    stock_items: list[ProfitAnalysisByMarketItem]
    """Per-security P&L items"""


class FlowItem:
    """One profit-analysis flow record."""

    executed_date: str
    """Execution date string, e.g. ``"2024-01-15"``"""
    executed_timestamp: Optional[str]
    """Execution timestamp as a Unix-seconds string (``None`` when not yet executed)"""
    code: str
    """Security code / ticker"""
    direction: FlowDirection
    """Direction of the flow"""
    executed_quantity: str
    """Executed quantity"""
    executed_price: str
    """Executed price"""
    executed_cost: str
    """Executed cost"""
    describe: str
    """Human-readable description"""


class ProfitAnalysisFlows:
    """Response for :meth:`PortfolioContext.profit_analysis_flows`."""

    flows_list: list[FlowItem]
    """Paginated list of flow items"""
    has_more: bool
    """Whether there are more pages"""


# ── AlertContext ──────────────────────────────────────────────────

class AlertValueMap:
    """Trigger value of a price alert (exactly one field is populated)."""

    price: Optional[Decimal]
    """Absolute price threshold, e.g. ``500``"""
    chg: Optional[float]
    """Percentage-change threshold, e.g. ``5``"""


class AlertItem:
    """One price alert."""

    id: str
    """Alert ID"""
    indicator_id: str
    """Condition: ``"1"``=price_rise, ``"2"``=price_fall, ``"3"``=pct_rise, ``"4"``=pct_fall"""
    enabled: bool
    """Whether the alert is active"""
    frequency: int
    """Frequency: 1=daily, 2=every_time, 3=once"""
    scope: int
    """Scope"""
    text: str
    """Display text, e.g. ``"价格涨到 600"``"""
    state: list[int]
    """Trigger state flags"""
    value_map: AlertValueMap
    """Trigger value, e.g. ``{"price":"500"}`` or ``{"chg":"5"}``"""


class AlertSymbolGroup:
    """Alert items for one security."""

    symbol: str
    """Security symbol"""
    code: str
    """Ticker code (without market)"""
    market: str
    """Market, e.g. ``"HK"``"""
    name: str
    """Security name"""
    price: str
    """Latest price"""
    chg: str
    """Day change amount"""
    p_chg: str
    """Day change percentage"""
    product: str
    """Product type"""
    indicators: list[AlertItem]
    """Alert items"""


class AlertList:
    """Alert list response."""

    lists: list[AlertSymbolGroup]
    """Alert groups per security"""


class AlertCondition:
    """Alert trigger condition."""

    class PriceRise(AlertCondition): ...
    """Price rises above threshold"""
    class PriceFall(AlertCondition): ...
    """Price falls below threshold"""
    class PercentRise(AlertCondition): ...
    """Percentage rises above threshold"""
    class PercentFall(AlertCondition): ...
    """Percentage falls below threshold"""


class AlertFrequency:
    """Alert trigger frequency."""

    class Daily(AlertFrequency): ...
    """Trigger once per day"""
    class EveryTime(AlertFrequency): ...
    """Trigger every time condition is met"""
    class Once(AlertFrequency): ...
    """Trigger only once"""


class AlertContext:
    """
    Price alert management context.

    Examples:
        ::

            from longbridge.openapi import Config, AlertContext, AlertCondition, AlertFrequency

            config = Config.from_env()
            ctx = AlertContext(config)

            ctx.add("700.HK", AlertCondition.PriceRise, "600", AlertFrequency.Once)
            alerts = ctx.list()
            for group in alerts.lists:
                print(group.symbol, len(group.indicators), "alerts")
    """

    def __init__(self, config: "Config") -> None:
        """Create an AlertContext."""
        ...

    def list(self) -> "AlertList":
        """List all price alerts."""
        ...

    def add(
        self,
        symbol: str,
        condition: "AlertCondition",
        trigger_value: str,
        frequency: "AlertFrequency",
    ) -> None:
        """
        Add a price alert.

        Args:
            symbol: Security symbol
            condition: Trigger condition
            trigger_value: Threshold value, e.g. ``"600"`` (price) or ``"5"`` (percentage)
            frequency: How often to trigger
        """
        ...

    def update(self, item: "AlertItem") -> None:
        """Update an existing price alert."""
        ...

    def delete(self, alert_ids: list[str]) -> None:
        """Delete price alerts."""
        ...


# ── DCAContext ────────────────────────────────────────────────────

class DcaPlan:
    """One DCA (dollar-cost averaging) investment plan."""

    plan_id: str
    """Plan ID"""
    status: DCAStatus
    """Plan status"""
    symbol: str
    """Security symbol"""
    member_id: str
    """Member ID"""
    aaid: str
    """Account ID"""
    account_channel: str
    """Account channel"""
    display_account: str
    """Display account"""
    market: Market
    """Market"""
    per_invest_amount: str
    """Investment amount per period"""
    invest_frequency: DCAFrequency
    """Investment frequency"""
    invest_day_of_week: str
    """Day of week for weekly plans"""
    invest_day_of_month: str
    """Day of month for monthly plans"""
    allow_margin_finance: bool
    """Whether margin finance is allowed"""
    alter_hours: str
    """Reminder time"""
    created_at: str
    """Creation time"""
    updated_at: str
    """Last updated time"""
    next_trd_date: str
    """Next investment date"""
    stock_name: str
    """Security name"""
    cum_amount: str
    """Cumulative invested amount"""
    issue_number: int
    """Number of completed investment periods"""
    average_cost: str
    """Average cost"""
    cum_profit: str
    """Cumulative profit/loss"""


class DcaCreateResult:
    """
    Result of creating or updating a DCA plan
    """

    plan_id: str
    """
    The created or updated plan ID
    """

class DcaList:
    """DCA plan list response."""

    plans: list[DcaPlan]
    """DCA plans"""


class DcaStats:
    """DCA statistics response."""

    active_count: str
    """Number of active plans"""
    finished_count: str
    """Number of finished plans"""
    suspended_count: str
    """Number of suspended plans"""
    nearest_plans: list[DcaPlan]
    """Nearest upcoming plans"""
    rest_days: str
    """Days until next investment"""
    total_amount: str
    """Total invested amount"""
    total_profit: str
    """Total profit/loss"""


class DcaSupportInfo:
    """DCA support info for one security."""

    symbol: str
    """Security symbol"""
    support_regular_saving: bool
    """Whether DCA is supported for this security"""


class DcaSupportList:
    """DCA support check response."""

    infos: list[DcaSupportInfo]
    """Support info per security"""


class DcaHistoryRecord:
    """One DCA execution record."""

    created_at: str
    """Execution time"""
    order_id: str
    """Associated order ID"""
    status: str
    """Status"""
    action: str
    """Action type"""
    order_type: str
    """Order type"""
    executed_qty: str
    """Executed quantity"""
    executed_price: str
    """Executed price"""
    executed_amount: str
    """Executed amount"""
    rejected_reason: str
    """Rejection reason (if any)"""
    symbol: str
    """Security symbol"""


class DcaHistoryResponse:
    """DCA execution history response."""

    records: list[DcaHistoryRecord]
    """Execution history records"""
    has_more: bool
    """Whether more records exist"""


class DcaCalcDateResult:
    """Result for :meth:`DCAContext.calc_date`."""

    trade_date: str
    """Next projected trade date (unix timestamp string)"""


class DCAFrequency:
    """DCA investment frequency."""

    class Daily(DCAFrequency): ...
    """Daily investment"""
    class Weekly(DCAFrequency): ...
    """Weekly investment"""
    class Fortnightly(DCAFrequency): ...
    """Fortnightly (every two weeks) investment"""
    class Monthly(DCAFrequency): ...
    """Monthly investment"""


class DCAStatus:
    """DCA plan status."""

    class Active(DCAStatus): ...
    """Active plan"""
    class Suspended(DCAStatus): ...
    """Suspended plan"""
    class Finished(DCAStatus): ...
    """Permanently finished plan"""


class DCAContext:
    """
    Dollar-cost averaging (DCA) plan management context.

    Examples:
        ::

            from longbridge.openapi import Config, DCAContext, DCAFrequency

            config = Config.from_env()
            ctx = DCAContext(config)

            # Check support
            support = ctx.check_support(["AAPL.US", "700.HK"])
            for info in support.infos:
                print(info.symbol, info.support_regular_saving)

            # Get stats
            stats = ctx.stats()
            print("Active plans:", stats.active_count)
    """

    def __init__(self, config: "Config") -> None:
        """Create a DCAContext."""
        ...

    def list(
        self,
        status: "DCAStatus | None" = None,
        symbol: str | None = None,
    ) -> "DcaList":
        """
        List DCA plans.

        Args:
            status: Filter by plan status (``None`` = all)
            symbol: Filter by security symbol
        """
        ...

    def create(
        self,
        symbol: str,
        amount: str,
        frequency: "DCAFrequency",
        day_of_week: str | None = None,
        day_of_month: int | None = None,
        allow_margin: bool = False,
    ) -> "DcaCreateResult":
        """
        Create a new DCA plan.

        Args:
            symbol: Security symbol
            amount: Investment amount per period
            frequency: Investment frequency
            day_of_week: Day of week for weekly plans, e.g. ``"Mon"``
            day_of_month: Day of month for monthly plans (1–28)
            allow_margin: Whether to allow margin finance
        """
        ...

    def update(
        self,
        plan_id: str,
        amount: str | None = None,
        frequency: "DCAFrequency | None" = None,
        day_of_week: str | None = None,
        day_of_month: int | None = None,
        allow_margin: bool | None = None,
    ) -> "DcaCreateResult":
        """
        Update an existing DCA plan. Only the provided fields are changed.

        Args:
            plan_id: Plan ID
            amount: Investment amount per period
            frequency: Investment frequency
            day_of_week: Day of week for weekly plans, e.g. ``"Mon"``
            day_of_month: Day of month for monthly plans (1–28)
            allow_margin: Whether to allow margin finance
        """
        ...

    def pause(self, plan_id: str) -> None:
        """Pause (suspend) a DCA plan."""
        ...

    def resume(self, plan_id: str) -> None:
        """Resume a suspended DCA plan."""
        ...

    def stop(self, plan_id: str) -> None:
        """Permanently stop a DCA plan."""
        ...

    def history(
        self,
        plan_id: str,
        page: int = 1,
        limit: int = 20,
    ) -> "DcaHistoryResponse":
        """
        Get execution history for a DCA plan.

        Args:
            plan_id: Plan ID
            page: Page number (1-based)
            limit: Results per page
        """
        ...

    def stats(self, symbol: str | None = None) -> "DcaStats":
        """
        Get DCA statistics.

        Args:
            symbol: Optional security filter
        """
        ...

    def check_support(self, symbols: list[str]) -> "DcaSupportList":
        """
        Check DCA support for a list of securities.

        Args:
            symbols: List of security symbols
        """
        ...

    def calc_date(
        self,
        symbol: str,
        frequency: "DCAFrequency",
        day_of_week: str | None = None,
        day_of_month: int | None = None,
    ) -> "DcaCalcDateResult":
        """
        Calculate the next projected trade date for a DCA plan.

        Args:
            symbol: Security symbol, e.g. ``"700.HK"``
            frequency: Investment frequency
            day_of_week: Day of week for weekly/fortnightly plans, e.g. ``"Mon"``
            day_of_month: Day of month for monthly plans (1–28)
        """
        ...

    def set_reminder(self, hours: str) -> None:
        """
        Update the advance reminder time for DCA plans.

        Args:
            hours: Reminder advance hours; must be ``"1"``, ``"6"``, or ``"12"``
        """
        ...


# ── SharelistContext ──────────────────────────────────────────────

class SharelistStock:
    """A stock in a community sharelist."""

    symbol: str
    """Security symbol"""
    name: str
    """Security name"""
    market: str
    """Market, e.g. ``"HK"``"""
    code: str
    """Ticker code"""
    intro: str
    """Brief description"""
    unread_change_log_category: str
    """Unread change log category"""
    change: str | None
    """Day change percentage"""
    last_done: str | None
    """Latest price"""
    trade_status: int | None
    """Trade status code"""
    latency: bool | None
    """Whether delayed quote"""


class SharelistScopes:
    """Sharelist subscription scopes."""

    subscription: bool
    """Whether the current user is subscribed"""
    is_self: bool
    """Whether the current user is the creator"""


class SharelistInfo:
    """Sharelist information."""

    id: int
    """Sharelist ID"""
    name: str
    """Name"""
    description: str
    """Description"""
    cover: str
    """Cover image URL"""
    subscribers_count: int
    """Number of subscribers"""
    this_year_chg: str
    """YTD change percentage"""
    stocks: list[SharelistStock]
    """Constituent stocks"""
    subscribed: bool
    """Whether the current user is subscribed"""
    chg: str
    """Day change percentage"""
    sharelist_type: int
    """Type: 0=regular, 3=official, 4=industry"""
    industry_code: str
    """Industry code (for industry sharelists)"""


class SharelistList:
    """Sharelist list response."""

    sharelists: list[SharelistInfo]
    """User's own and followed sharelists"""
    subscribed_sharelists: list[SharelistInfo]
    """Subscribed sharelists"""
    tail_mark: str
    """Pagination cursor for subscribed list"""


class SharelistDetail:
    """Sharelist detail response."""

    sharelist: SharelistInfo
    """Sharelist info"""
    scopes: SharelistScopes
    """Subscription scopes"""


class SharelistContext:
    """
    Community sharelist management context.

    Examples:
        ::

            from longbridge.openapi import Config, SharelistContext

            config = Config.from_env()
            ctx = SharelistContext(config)

            lists = ctx.list(20)
            for sl in lists.sharelists:
                print(sl.name, len(sl.stocks), "stocks")
    """

    def __init__(self, config: "Config") -> None:
        """Create a SharelistContext."""
        ...

    def list(self, count: int = 20) -> "SharelistList":
        """
        List user's own and subscribed sharelists.

        Args:
            count: Maximum number of results
        """
        ...

    def detail(self, id: int) -> "SharelistDetail":
        """
        Get sharelist detail with constituent stocks.

        Args:
            id: Sharelist ID
        """
        ...

    def popular(self, count: int = 20) -> "SharelistList":
        """
        Get popular / trending sharelists.

        Args:
            count: Maximum number of results
        """
        ...

    def create(self, name: str, description: str | None = None) -> None:
        """
        Create a new community sharelist.

        Args:
            name: Sharelist name
            description: Optional description
        """
        ...

    def delete(self, id: int) -> None:
        """
        Delete a sharelist.

        Args:
            id: Sharelist ID
        """
        ...

    def add_securities(self, id: int, symbols: list[str]) -> None:
        """
        Add securities to a sharelist.

        Args:
            id: Sharelist ID
            symbols: Security symbols to add
        """
        ...

    def remove_securities(self, id: int, symbols: list[str]) -> None:
        """
        Remove securities from a sharelist.

        Args:
            id: Sharelist ID
            symbols: Security symbols to remove
        """
        ...

    def sort_securities(self, id: int, symbols: list[str]) -> None:
        """
        Reorder securities in a sharelist.

        Args:
            id: Sharelist ID
            symbols: Security symbols in desired order
        """
        ...


# ── QuoteContext extensions ───────────────────────────────────────

class ShortPositionsItem:
    """One short-position data point (unified for US and HK markets)."""

    timestamp: str
    """Trading date (RFC 3339)"""
    rate: str
    """Short ratio (both markets)"""
    close: str
    """Closing price (both markets)"""
    current_shares_short: str
    """[US] Number of short shares outstanding"""
    avg_daily_share_volume: str
    """[US] Average daily share volume"""
    days_to_cover: str
    """[US] Days to cover ratio"""
    amount: str
    """[HK] Short sale amount (HKD)"""
    balance: str
    """[HK] Short position balance"""
    cost: str
    """[HK] Cost / closing price"""


class ShortPositionsResponse:
    """Short interest / positions response (HK or US)."""

    data: List[ShortPositionsItem]
    """Short position data points"""


class ShortTradesItem:
    """One short-trade data point (unified for US and HK markets)."""

    timestamp: str
    """Trading date (RFC 3339)"""
    rate: str
    """Short ratio"""
    close: str
    """Closing price"""
    nus_amount: str
    """[US] NYSE short amount"""
    ny_amount: str
    """[US] NY short amount"""
    total_amount: str
    """[US] Total short amount"""
    amount: str
    """[HK] Short sale amount"""
    balance: str
    """[HK] Short position balance"""


class ShortTradesResponse:
    """Short trade records response (HK or US)."""

    data: List[ShortTradesItem]
    """Short trade data points"""


class OptionVolumeStats:
    """Real-time option call/put volume response."""

    symbol: str
    """Underlying security symbol"""
    call_volume: int
    """Total call volume"""
    put_volume: int
    """Total put volume"""


class OptionVolumeDailyStat:
    """One day's option volume statistics."""

    symbol: str
    """Underlying security symbol"""
    date: date
    """Trading date"""
    call_volume: int
    """Call volume"""
    put_volume: int
    """Put volume"""
    call_open_interest: int
    """Call open interest"""
    put_open_interest: int
    """Put open interest"""
    total_volume: int
    """Total options volume (calls + puts)"""
    total_open_interest: int
    """Total open interest (calls + puts)"""
    pc_vol: float
    """Put/call volume ratio"""
    pc_oi: float
    """Put/call open interest ratio"""


class OptionVolumeDaily:
    """Daily historical option volume response."""

    symbol: str
    """Underlying security symbol"""
    stats: list[OptionVolumeDailyStat]
    """Daily option volume records"""


# ── US-market API types ────────────────────────────────────────────

class USCryptoOverview:
    """US cryptocurrency market overview. Returned by QuoteContext.us_crypto_overview."""

    symbol: str
    """User-facing trading-pair symbol, e.g. ``"BTCUSD.BKKT"``"""
    name: str
    """Cryptocurrency full name"""
    ticker: str
    """Ticker / pair code, e.g. ``"BTCUSD"``"""
    base_asset: str
    """Base asset code, e.g. ``"BTC"``"""
    currency: str
    """Quote currency"""
    all_time_high: str
    """All-time high price"""
    all_time_high_date: str
    """All-time high date"""
    all_time_low: str
    """All-time low price"""
    all_time_low_date: str
    """All-time low date"""
    ipo_date: str
    """IPO / genesis date"""
    issue_price: str
    """Issue price"""
    shares: str
    """Total supply"""
    official_web_address: str
    """Official website URL"""
    logo: str
    """Logo image URL"""
    wiki_url: str
    """In-app wiki URL"""
    profile: str
    """Extended profile as JSON string"""


class USReportPeriod:
    """One reporting period window."""
    start_date: str
    end_date: str
    report_txt: str

class USFinancialISItem:
    """One income-statement entry."""
    revenue: str
    net_income: str
    net_margin: str
    report: "USReportPeriod"

class USFinancialBSItem:
    """One balance-sheet entry."""
    debt_assets_ratio: str
    total_assets: str
    total_liabilities: str
    report: "USReportPeriod"

class USFinancialCFItem:
    """One cash-flow entry."""
    operating: str
    investing: str
    financing: str
    report: "USReportPeriod"

class USFinancialOverview:
    """US financial overview (IS + BS + CF by period)."""
    ccy_symbol: str
    report_type: str
    is_list: List["USFinancialISItem"]
    bs_list: List["USFinancialBSItem"]
    cf_list: List["USFinancialCFItem"]

class USKeyMetricItem:
    """One period entry in key financial metrics."""
    ff_period: str
    ff_year: int
    fp_end: str
    report_txt: str
    rpt_date: str
    fields: List[Any]

class USKeyFinancialMetrics:
    """US key financial metrics (ROE, margins, debt ratio) by period."""
    currency: str
    report: str
    empty_fields: List[str]
    list: List["USKeyMetricItem"]

class USAIChatData:
    """AI chat context in analyst consensus."""
    agent_id: str
    handoff_agent_id: str
    symbol: str
    text: str
    chat_type: str
    workflow_type: str

class USConsensusEstimate:
    """Actual vs estimated value for one consensus metric."""
    actual: str
    estimate: str


class USConsensusItem:
    """One fiscal-year entry in USAnalystConsensus.list."""
    ebit: "USConsensusEstimate"
    eps: "USConsensusEstimate"
    fiscal_year: int
    report_txt: str
    revenue: "USConsensusEstimate"


class USAnalystConsensus:
    """US analyst consensus estimates and AI analysis."""
    ai_summary: str
    aichat_data: "USAIChatData"
    currency: str
    report: str
    list: List["USConsensusItem"]
    opt_reports: List[str]
    h5_data: Any


class USCashEntry:
    """One cash currency entry in USAssetOverview."""

    currency: str
    """Currency code, e.g. ``"USD"``"""
    frozen_buy_cash: str
    """Cash frozen for pending buy orders"""
    outstanding: str
    """Unsettled cash (positive = receivable, negative = payable)"""
    settled_cash: str
    """Settled cash balance"""
    total_amount: str
    """Total cash amount"""
    total_cash: str
    """Total available cash"""


class USCryptoEntry:
    """One cryptocurrency holding in USAssetOverview."""

    asset_type: str
    """Asset type, e.g. ``"CRYPTO"``"""
    symbol: str
    """Trading-pair code, e.g. ``"BTCUSD"``; the user-facing symbol is ``"<symbol>.<market>"``, e.g. ``"BTCUSD.BKKT"``"""
    quantity: str
    """Holding quantity"""
    currency: str
    """Settlement currency"""
    average_cost: str
    """Average cost price; empty when the server has none"""
    market: str
    """Market code, e.g. ``"BKKT"``"""
    trade_status: str
    prev_close: str
    last_done: str
    market_price: str
    pretrade_close: str
    stock_invest_of_today: str
    today_pl: str
    pretrade_stock_invest_of_today: str
    pretrade_today_pl: str
    night_last_done: str
    night_prev_close: str
    position_side: str
    open_position_time: str
    """Position open time (Unix-second string; ``"0"`` when unknown)"""
    name: str
    """Asset name, e.g. ``"Bitcoin"``"""
    industry_counter_id: str
    """Industry counter_id"""
    industry_name: str
    """Industry name"""


class USStockEntry:
    """One stock/equity position in USAssetOverview."""

    symbol: str
    """Ticker code, e.g. ``"AAPL"``"""
    full_symbol: str
    """Qualified symbol, e.g. ``"AAPL.US"``"""
    asset_type: str
    quantity: str
    currency: str
    average_cost: str
    market: str
    trade_status: str
    prev_close: str
    last_done: str
    market_price: str
    pretrade_close: str
    stock_invest_of_today: str
    today_pl: str
    pretrade_stock_invest_of_today: str
    pretrade_today_pl: str
    night_last_done: str
    night_prev_close: str
    position_side: str
    open_position_time: str
    name: str
    industry_counter_id: str
    industry_name: str


class USAssetOverview:
    """US account asset snapshot. Returned by TradeContext.us_asset_overview."""

    account_type: str
    """Account type code"""
    asset_timestamp: int
    """Snapshot timestamp (Unix seconds)"""
    cash_buy_power: str
    """Available cash buying power"""
    overnight_buy_power: str
    """Overnight buying power"""
    currency: str
    """Account currency"""
    cash_list: List[USCashEntry]
    """Cash balances by currency"""
    stock_list: List["USStockEntry"]
    """Stock/equity positions"""
    option_list: List[Any]
    """Option positions"""
    crypto_list: List[USCryptoEntry]
    """Cryptocurrency positions"""


class USRealizedPLMetric:
    """One time-period metric within a USRealizedPLEntry."""

    amount: str
    """Realized P&L amount"""
    period: int
    """Period code (server-defined)"""
    rate: str
    """Realized P&L rate"""


class USRealizedPLEntry:
    """One asset-category entry in USRealizedPL. category: 0=all, 1=stock, 2=option, 3=crypto."""

    category: int
    """Asset category code"""
    currency: str
    """Currency"""
    metrics: List[USRealizedPLMetric]
    """Time-period metrics"""


class USRealizedPL:
    """Realized P&L response for a US account. Returned by TradeContext.us_realized_pl."""

    realized_pl_list: List[USRealizedPLEntry]
    """Per-category realized P&L entries"""


class USAvailableHolding:
    """Quantity of a US holding that is available to trade. Returned by TradeContext.us_available_holding."""

    available_qty: str
    """Quantity available to sell (long) or buy to cover (short); negative for a short position"""


class USBuyLimitInfo:
    """Buying power in USCashAndBuyPower."""

    currency: str
    """Currency"""
    cash_buy_power: str
    """Cash buying power"""
    overnight_buy_power: str
    """Overnight buying power"""
    day_trade_buy_power: str
    """Day-trade buying power"""
    instant_buy_power: str
    """Instant buying power"""
    intraday_margin_buy_power: str
    """Intraday margin buying power"""
    option_buy_power: str
    """Option buying power"""
    crypto_buy_power: str
    """Crypto buying power"""
    mme: str
    """Margin maintenance excess used for buying power"""


class USCashDetail:
    """One cash currency entry in USCashAndBuyPower."""

    currency: str
    """Currency"""
    total_amount: str
    """Total cash"""
    available_cash: str
    """Available cash"""
    withdraw_cash: str
    """Withdrawable cash"""
    frozen_cash: str
    """Cash frozen for pending orders"""
    settled_cash: str
    """Settled cash"""
    outstanding: str
    """Outstanding (unsettled) amount"""
    external_amount: str
    """Amount held for external use (e.g. IPO or fund subscriptions)"""


class USMarginStatus:
    """Margin account status in USCashAndBuyPower."""

    currency: str
    """Currency"""
    nlv: str
    """Net liquidation value"""
    margin_equity: str
    """Margin equity"""
    margin_maintenance_excess: str
    """Margin maintenance excess"""
    mmr: str
    """Maintenance margin requirement"""
    reg_t_excess: str
    """Regulation T excess"""
    sma: str
    """Special memorandum account"""


class USCashAndBuyPower:
    """Cash, buying power and margin status of a US account. Returned by TradeContext.us_cash_and_buy_power."""

    buy_limit_info: USBuyLimitInfo
    """Buying power"""
    cash_list: List[USCashDetail]
    """Cash per currency"""
    margin_status: USMarginStatus
    """Margin account status"""


class USTransaction:
    """One record in USTransactionHistory."""

    title: str
    """Display title"""
    biz_code: str
    """Business code"""
    biz_code_name: str
    """Business code name"""
    amount: str
    """Amount; negative for outflows"""
    currency: str
    """Currency"""
    symbol: str
    """Security symbol, if the record relates to one (e.g. ``"AAPL.US"``)"""
    market: str
    """Market code"""
    equity_type: str
    """Holding type"""
    position_side: str
    """Position side"""
    quantity: str
    """Quantity"""
    quantity_description: str
    """Quantity description"""
    ref_no: str
    """Reference number"""
    remark: str
    """Remark"""
    create_at: Optional[datetime]
    """Creation time"""
    done_at: Optional[datetime]
    """Completion time"""


class USTransactionHistory:
    """One page of US account transaction history. Returned by TradeContext.us_transaction_history."""

    current_page: int
    """Current page number"""
    items: List[USTransaction]
    """Records on this page. There is no total count: a page shorter than the requested size is the last one."""


class USExchangeRate:
    """One exchange rate in USExchangeRates."""

    universal_key: str
    """Account channel the rates apply to, e.g. ``us_lb_apex`` (outer ``universal_exchanges`` key)"""
    spec_key: str
    """Rate type, e.g. ``am`` or ``reference`` (inner ``spec_exchanges`` key)"""
    base_currency: str
    """Base currency"""
    other_currency: str
    """Other (quote) currency"""
    bid_rate: str
    """Bid rate; empty if not provided"""
    offer_rate: str
    """Offer rate; empty if not provided"""
    average_rate: str
    """Average rate; empty if not provided"""


class USExchangeRates:
    """Exchange rates of a US account. Returned by TradeContext.us_exchange_rates.

    The upstream two-level map is flattened into ``exchanges``, sorted by the two
    upstream map keys, which are kept on each entry as ``universal_key`` and ``spec_key``.
    """

    exchanges: List[USExchangeRate]
    """Exchange rates"""


class USOrderHistory:
    """One order state-transition entry within USOrderDetail."""
    exec_type: int
    status: str
    price: str
    qty: str
    time: str
    msg: str
    is_manually: bool
    opp_party_id: str
    trd_match_id: str
    operator: str
    op_entrust_way: str
    cxl_rej_response_to: int
    withdrawal_reason: str
    opp_name: str
    exec_id: str


class USButtonControl:
    """Action-button state for an order."""
    withdraw: int
    replace: int
    exceptionable: List[str]


class USChargeItem:
    """One fee category within USChargeDetail."""
    code: int
    name: str
    fees: List[str]


class USChargeDetail:
    """Fee breakdown for an order."""
    currency: str
    total_amount: str
    items: List["USChargeItem"]


class USAttachedOrder:
    """One bracket/conditional sub-order attached to a main order."""
    attached_type_display: int
    executed_qty: str
    quantity: str
    status: str
    trigger_price: str
    order_id: str
    gtd: str
    time_in_force: int
    tag: int
    activate_order_type: str
    activate_rth: int
    submit_price: str
    symbol: str
    withdrawn: bool


class USOrderDetail:
    """Full typed order object within USOrderDetailResponse."""
    id: str
    aaid: str
    account_channel: str
    action: int
    symbol: str
    underlying_symbol: str
    security_type: str
    name: str
    currency: str
    trade_currency: str
    order_type: str
    status: str
    price: str
    quantity: str
    executed_qty: str
    executed_price: str
    executed_amount: str
    operate_direction: str
    time_in_force: int
    gtd: str
    tag: int
    msg: str
    force_only_rth: int
    submitted_at: str
    done_at: str
    trigger_price: str
    trigger_at: str
    trigger_status: int
    trigger_exchange: str
    trigger_last_done: str
    trigger_count: int
    tailing_amount: str
    tailing_percent: str
    limit_offset: str
    limit_depth_level: int
    market_price: str
    submitted_amount: str
    estimated_fee: str
    free_status: int
    free_amount: str
    free_currency: str
    deductions_status: int
    deductions_amount: str
    deductions_currency: str
    platform_deductions_status: int
    platform_deductions_amount: str
    platform_deductions_currency: str
    display_account: str
    settlement_account: str
    settlement_channel: str
    customer_name: str
    real_name: str
    en_name: str
    joint_real_name: str
    joint_en_name: str
    org_id: str
    bcan: str
    op_entrust_way: int
    op_entrust_way_name: str
    remark: str
    notice: str
    short_sell_type: int
    ploy_type: str
    ploy_id: str
    ploy_status: str
    trend: int
    withdrawal_reason: str
    activate_order_type: str
    activate_rth: int
    submit_price: str
    contract_direction: str
    strike_price: str
    contract_size: str
    monitor_price: str
    button_control: "USButtonControl"
    charge_detail: Optional["USChargeDetail"]
    attached_orders: List["USAttachedOrder"]
    order_histories: List["USOrderHistory"]


class USOrderDetailResponse:
    """Response for TradeContext.us_order_detail."""
    order: Optional["USOrderDetail"]
    current_attached_order: Optional["USOrderDetail"]
    current_millisecond: str


class USRankTag:
    """A rank tag entry for a US company overview."""

    key: str
    location: int
    title: str
    text: str
    rank_type: int
    highlight_text: str


class USSharelistItem:
    """One entry in USCompanyOverview.share_list."""
    chg: str
    id: str
    name: str


class USCompanyOverview:
    """US company overview. Returned by FundamentalContext.us_company_overview."""

    intro: str
    market_cap: str
    ccy_symbol: str
    top_rank_tags: List[USRankTag]
    detail_url: str
    share_list: List["USSharelistItem"]


class USValuationMetric:
    """One valuation metric in USValuationOverview.metrics (e.g. key="pe")."""

    circle: str
    part: str
    metric: str
    desc: str
    industry_median: str


class USValuationOverview:
    """US valuation overview. Returned by FundamentalContext.us_valuation_overview."""

    metrics: Dict[str, "USValuationMetric"]
    """Map of metric key (e.g. ``"pe"``) to :class:`USValuationMetric`"""
    indicator: str
    range: int
    date: str
    ccy_symbol: str
    aichat_data: "USAIChatData"
    ai_summary: str


class USFinancialStatementField:
    """One financial line item within a USFinancialStatementPeriod."""

    display_order: int
    field: str
    id: str
    level: int
    name: str
    value: str
    value_type: str
    yoy: str


class USFinancialStatementPeriod:
    """One reporting period in USFinancialStatement."""

    ff_period: str
    ff_year: int
    fields: List["USFinancialStatementField"]
    fp_end: str
    report_txt: str
    rpt_date: str


class USFinancialStatement:
    """US financial statement (IS/BS/CF). Returned by FundamentalContext.us_financial_statement."""

    currency: str
    report: str
    list: List["USFinancialStatementPeriod"]
    empty_fields: List[str]
    """Currency"""


class USFiscalYearDividend:
    """Per-fiscal-year dividend row for a US ETF."""

    dividend: str
    dividend_yield: str
    fiscal_year: str
    currency: str
    fiscal_year_range: str


class USETFDividendInfo:
    """US ETF dividend history. Returned by FundamentalContext.us_etf_dividend_info."""

    dividend_ttm: str
    """TTM dividend per share"""
    dividend_yield_ttm: str
    """TTM dividend yield"""
    dividend_frequency: str
    """Distribution frequency"""
    currency: str
    """Currency"""
    fiscal_year_info: List["USFiscalYearDividend"]
    """Per-fiscal-year dividend records"""


class USDividendItem:
    """A single US dividend payment record."""

    dividend: str
    """Dividend per share"""
    dividend_type: str
    """Dividend type"""
    ex_date: str
    """Ex-dividend date"""
    payment_date: str
    """Payment date"""
    record_date: str
    """Record date"""


class USRecentDividend:
    """Trailing-12-month dividend summary."""

    dividend_ttm: str
    dividend_yield_ttm: str
    payouts: str
    currency: str


class USDividendHistoryItem:
    """One fiscal-year row in dividend_history or payout_ratios."""

    fiscal_year: str
    fiscal_year_range: str
    total_shareholder_yield: str
    dividend: str
    dividend_yield: str
    dividend_growth_rate: str
    dividend_payout_ratio: str
    dividend_to_cashflow_ratio: str
    net_buyback: str
    net_buyback_yield: str
    net_buyback_growth_rate: str
    net_buyback_payout_ratio: str
    net_buyback_to_cashflow_ratio: str
    currency: str


class USDividendPayoutRecord:
    """One actual dividend payment event."""

    dividend: str
    dividend_type: str
    currency: str
    ex_date: str
    payment_date: str
    record_date: str
    title: str
    start_time_unix: str


class USCompanyDividends:
    """US company historical dividends. Returned by FundamentalContext.us_company_dividends."""

    recent_dividends: "USRecentDividend"
    dividend_history: List["USDividendHistoryItem"]
    payout_ratios: List["USDividendHistoryItem"]
    dividend_payout_history: List["USDividendPayoutRecord"]


class USETFFile:
    """A single ETF document entry."""

    file_name: str
    file_path: str
    update_date: str
    code: str
    format: str


class USETFFilesResponse:
    """US ETF document list. Returned by FundamentalContext.us_etf_files."""

    files: List[USETFFile]
    """Document entries"""

# ── AI Agent ──────────────────────────────────────────────────────

class Workspace:
    """A Workspace the current account belongs to."""

    id: str
    """Workspace ID"""
    name: str
    """Workspace name"""
    created_at: int
    """Creation time, Unix timestamp in seconds"""
    updated_at: int
    """Last updated time, Unix timestamp in seconds"""

class WorkspacesResponse:
    """Response for AgentContext.workspaces / AsyncAgentContext.workspaces."""

    workspaces: list[Workspace]
    """Workspaces the current account belongs to"""

class Agent:
    """An Agent in a Workspace."""

    uid: str
    """Agent UID, used as the ``agent_id`` argument of
    AgentContext.conversation"""
    name: str
    """Agent name"""
    description: str
    """Agent description"""
    mode: str
    """Agent mode, e.g. ``"chat"``"""
    icon: str
    """Icon URL"""
    is_published: bool
    """Whether published; only published Agents can start conversations"""
    published_at: int
    """Publish time, Unix timestamp in seconds; 0 if unpublished"""
    created_at: int
    """Creation time, Unix timestamp in seconds"""
    updated_at: int
    """Last updated time, Unix timestamp in seconds"""

class AgentsResponse:
    """Response for AgentContext.agents / AsyncAgentContext.agents."""

    agents: list[Agent]
    """Agent list"""
    total: int
    """Total number of matching Agents"""

class ConversationStatus:
    """Final run status of a conversation."""

    class Succeeded(ConversationStatus):
        """The run completed successfully"""

        ...

    class Interrupted(ConversationStatus):
        """The run is paused, waiting for AgentContext.continue_conversation"""

        ...

    class Failed(ConversationStatus):
        """The run failed"""

        ...

    class Stopped(ConversationStatus):
        """The run was stopped"""

        ...

class Reference:
    """A source referenced by the answer."""

    index: int
    """Reference index"""
    original_index: int
    """Original index in the source list, before any reranking"""
    ref_type: str
    """Reference kind, e.g. ``"NewsArticle"``"""
    id: str
    """Reference id"""
    title: str
    """Reference title"""
    url: str
    """Reference URL"""
    content: Any | None
    """Full reference payload as sent by the server. Kept as raw JSON
    because the field set varies by reference ``ref_type``"""

class QuestionOption:
    """One option of a Question."""

    label: str
    """Short UI label for the option"""
    description: str
    """Option text"""

class Question:
    """One question the Agent needs you to answer."""

    question: str
    """Question text"""
    options: list[QuestionOption]
    """Options; empty means free-form answer"""
    multi_select: bool
    """Whether multiple options may be selected"""

class HumanInteraction:
    """A single interaction requested while an Agent workflow is paused."""

    tool_call_id: str
    """Tool call that requested the interaction"""
    interrupt_id: str
    """Stable key expected by the answers map when continuing"""
    interaction_type: str
    """Interaction type such as `ask_human` or `trade_password`"""
    tool_name: str
    """Human-readable tool name"""
    questions: list[Question]
    """Questions and answer options presented to the user"""
    tool_args: Any
    """Original tool arguments, retained for host-specific UI rendering"""

class Interrupt:
    """Present when a conversation run is interrupted, waiting for
    AgentContext.continue_conversation."""

    node_id: str
    """ID of the node that triggered the interrupt"""
    tool_call_id: str
    """Tool call ID of this inquiry; used as the answer key when continuing"""
    questions: list[Question]
    """Questions you need to answer"""
    interactions: list[HumanInteraction]
    """Full interaction descriptors used to render and answer the pause"""
    message_id: int
    """ID of the paused message"""
    chat_id: int
    """ID of the owning conversation"""

class AgentError:
    """Present when a conversation run failed."""

    code: int
    """Error code"""
    message: str
    """Error message"""

class ConversationResponse:
    """
    Response for AgentContext.conversation / AgentContext.continue_conversation,
    and the final result of the streamed counterparts.
    """

    chat_uid: str
    """Conversation identifier, used for follow-up questions and
    troubleshooting"""
    message_id: str
    """Message ID of this round"""
    status: ConversationStatus
    """Final run status"""
    answer: str
    """Final answer text; valid when status is ConversationStatus.Succeeded"""
    references: list[Reference] | None
    """Sources referenced by the answer"""
    further_questions: list[str] | None
    """Suggested follow-up questions ("you might also ask")"""
    elapsed_time: float
    """Run duration in seconds"""
    interrupt: Interrupt | None
    """Present only when status is ConversationStatus.Interrupted"""
    error: AgentError | None
    """Present only when the run failed"""

class ChatStartedPayload:
    """Payload of a ``chat_started`` stream event."""

    chat_uid: str
    """Conversation identifier"""
    message_id: str
    """Message ID of this round"""
    chat_id: int
    """ID of the owning conversation"""
    error: str
    """Error detail; empty at start"""
    error_message: str
    """User-facing error message; empty at start"""

class MessagePayload:
    """
    Payload of a ``message`` stream event — an incremental text chunk. This
    is the highest-frequency event; concatenate ``text`` fragments in
    arrival order.
    """

    text: str
    """Incremental text fragment"""
    message_type: str
    """``"answer"`` — final answer text; ``"think"`` — reasoning process;
    ``"process"`` — stage progress description"""
    key: str
    """Identifier of the stream segment this fragment belongs to. Fragments
    with the same key form one continuous block — group by key when
    rendering"""
    started_at: int
    """Time this segment started, Unix timestamp in seconds"""
    stage: str
    """Stage identifier; only present when message_type is ``"process"``"""
    stage_title: str
    """Stage title while running; only present when message_type is
    ``"process"``"""
    stage_finished_title: str
    """Stage title after it finishes; only present when message_type is
    ``"process"``"""
    outputs: Any | None
    """Extra payload attached to the fragment; usually absent"""

class WorkflowStartedInputs:
    """
    ``inputs`` of a ``workflow_started`` stream event.
    """

    chat_id: int
    """ID of the owning conversation"""
    chat_uid: str
    """Conversation identifier"""
    message_id: str
    """Message ID of this round"""
    query: str
    """The question that was asked"""

class WorkflowStartedPayload:
    """
    Payload of a ``workflow_started`` stream event, observed right after
    ``chat_started``.
    """

    hit_cache: bool
    """Whether this run's answer was served from a cache"""
    inputs: WorkflowStartedInputs
    """Echoes the run's inputs"""
    started_at: int
    """Unix timestamp in seconds"""
    workflow_id: int
    """Internal workflow run ID"""

class ChatFinishedPayload:
    """
    Payload of a ``chat_finished`` stream event, observed once all
    ``message`` events for this round have been sent, shortly before
    ``workflow_finished``.
    """

    chat_id: int
    """ID of the owning conversation"""
    chat_uid: str
    """Conversation identifier"""
    message_id: str
    """Message ID of this round"""
    error: str
    """Empty string in every run observed so far"""
    error_message: str
    """Empty string in every run observed so far"""

class ChatTitleUpdatedPayload:
    """
    Payload of a ``chat_title_updated`` stream event — the server
    auto-generates a short title for the conversation as a UI convenience.
    Can arrive before *or* after ``workflow_finished``; not tied to the run's
    outcome.
    """

    chat_id: int
    """ID of the owning conversation"""
    chat_uid: str
    """Conversation identifier"""
    source: str
    """Where the title came from, e.g. ``"ai_generated"``"""
    title: str
    """The new (possibly truncated) title"""
    updated_at: int
    """Unix timestamp in seconds"""

class ThinkingStartedPayload:
    """
    Payload of a ``thinking_started`` stream event — the Agent has entered
    the reasoning phase (analyzing the question, planning tool calls).
    Between this and ``thinking_finished``, ``message`` events with
    ``message_type == "think"`` and tool-call events may arrive.
    """

    started_at: int
    """Start time, Unix timestamp in seconds"""

class ThinkingFinishedPayload:
    """
    Payload of a ``thinking_finished`` stream event — the reasoning phase is
    over; answer text (``message`` with ``message_type == "answer"``)
    follows.
    """

    finished_at: int
    """Finish time, Unix timestamp in seconds"""
    elapsed_time: int
    """Reasoning duration in seconds"""

class NodeToolUseStartedPayload:
    """
    Payload of a ``node_tool_use_started`` stream event — an ordinary tool
    call has started. Match it to its ``node_tool_use_finished`` counterpart
    by ``tool_use_id``.
    """

    tool_use_id: str
    """Unique ID of this call; matches the finished event"""
    tool_name: str
    """Localized display name of the tool"""
    tool_func_name: str
    """Locale-stable tool identifier; use this for logic keyed on the tool
    kind"""
    tool_args: str
    """Call arguments as a JSON string"""
    tips: str
    """Progress text suitable for direct display, e.g. ``"Searching the
    web..."``"""
    tip_chips: list[str]
    """Short tags accompanying tips; may be empty"""
    iteration: int
    """Round number. Calls in the same round (same iteration) run in
    parallel"""
    started_at: int
    """Start time, Unix timestamp in seconds"""

class NodeToolUseOutputs:
    """``outputs`` of a NodeToolUseFinishedPayload — only carries fields
    meant for display."""

    references: list[Reference] | None
    """Sources referenced by the tool result"""
    reference_domains: list[str] | None
    """Domains of the referenced sources"""
    query: str | None
    """The query the tool executed"""
    text: str | None
    """Raw response text of the tool"""
    tool_args: Any | None
    """Parsed request arguments"""
    data: Any | None
    """Structured result; present only for selected tools"""

class NodeToolUseFinishedPayload:
    """Payload of a ``node_tool_use_finished`` stream event — the tool call
    has ended."""

    tool_use_id: str
    """Matches the tool_use_id of the started event"""
    status: str
    """``"succeeded"`` / ``"failed"``"""
    error: str
    """Error description on failure"""
    elapsed_time: float
    """Call duration in seconds"""
    started_at: int
    """Start time, Unix timestamp in seconds"""
    tool_name: str
    """Localized display name"""
    tool_func_name: str
    """Locale-stable tool identifier"""
    tool_args: str
    """Call arguments as a JSON string"""
    tool_type: str
    """Tool category"""
    tips: str
    """Progress text"""
    tip_chips: list[str]
    """Short tags; may be empty"""
    iteration: int
    """Round number"""
    is_thinking: bool
    """True if the call happened during the thinking phase"""
    outputs: NodeToolUseOutputs
    """Filtered call results, for display"""

class SubagentStartedPayload:
    """
    Payload of a ``subagent_started`` stream event. When the Agent spawns a
    subagent to work on a sub-task, the subagent's lifecycle is reported
    with this dedicated event family instead of ``node_tool_use_*``.
    """

    node_id: str
    """ID of the node that spawned the subagent"""
    tool_use_id: str
    """Unique ID of this spawn; matches the finished event"""
    started_at: int
    """Start time, Unix timestamp in seconds"""
    goal: str
    """Goal assigned to the subagent"""
    prompt: str
    """Full task prompt given to the subagent"""
    subagent_id: str
    """Subagent identifier; may be empty"""
    tools: list[Any]
    """Tools granted to the subagent; may be empty"""

class SubagentProgressPayload:
    """
    Payload of a ``subagent_progress`` stream event, emitted every time the
    subagent calls one of its own tools. Use it to render a live timeline
    inside the subagent card.
    """

    node_id: str
    """ID of the node that spawned the subagent"""
    parent_tool_call_id: str
    """tool_use_id of the owning SubagentStarted event"""
    subagent_tool_name: str
    """Name of the tool the subagent called"""
    subagent_tool_args: str
    """Arguments of that call, as a JSON string"""
    subagent_status: str
    """Status of that call: ``"running"`` / ``"succeeded"`` / ``"failed"``"""
    subagent_duration_ms: int
    """Duration of that call in milliseconds"""
    subagent_iteration: int
    """The subagent's internal round number"""
    started_at: int
    """Start time, Unix timestamp in seconds"""

class SubagentOutputs:
    """``outputs`` of a SubagentFinishedPayload."""

    goal: str | None
    """The goal that was assigned to the subagent"""
    result: str | None
    """The subagent's result"""
    subagent_tools: list[Any] | None
    """Timeline of tool calls the subagent made"""

class SubagentFinishedPayload:
    """Payload of a ``subagent_finished`` stream event."""

    node_id: str
    """ID of the node that spawned the subagent"""
    tool_use_id: str
    """Matches the tool_use_id of SubagentStarted"""
    status: str
    """``"succeeded"`` / ``"failed"``"""
    started_at: int
    """Start time, Unix timestamp in seconds"""
    elapsed_time: float
    """Total subagent duration in seconds"""
    error: str
    """Error description on failure"""
    outputs: SubagentOutputs
    """Subagent result: goal, result, and the timeline of tool calls it
    made"""

class AgentToolStartedPayload:
    """
    Payload of an ``agent_tool_started`` stream event. When the Agent
    delegates to another Agent as a tool, that inner run is reported with
    the ``agent_tool_*`` family — the shape mirrors the subagent events.
    """

    node_id: str
    """ID of the calling node"""
    tool_use_id: str
    """Unique ID of this call; matches the finished event"""
    agent_tool_name: str
    """Identifier of the Agent being called"""
    title: str
    """Display title; may be empty"""
    started_at: int
    """Start time, Unix timestamp in seconds"""
    tool_args: str
    """Call arguments as a JSON string"""
    tool_name: str
    """Localized display name"""
    tips: str
    """Progress text; may be empty"""
    tip_chips: list[str]
    """Short tags; may be empty"""
    is_thinking: bool
    """True if called during the thinking phase"""

class AgentToolProgressPayload:
    """
    Payload of an ``agent_tool_progress`` stream event, emitted for each
    inner tool call the delegated Agent makes.
    """

    node_id: str
    """ID of the calling node"""
    parent_tool_call_id: str
    """tool_use_id of the owning AgentToolStarted event"""
    agent_tool_name: str
    """Identifier of the Agent being called"""
    inner_tool_name: str
    """Name of the inner tool the delegated Agent called"""
    inner_tool_args: str
    """Arguments of that inner call, as a JSON string"""
    status: str
    """Status of the inner call: ``"running"`` / ``"succeeded"`` /
    ``"failed"``"""
    duration_ms: int
    """Duration of the inner call in milliseconds"""
    started_at: int
    """Start time, Unix timestamp in seconds"""
    is_thinking: bool
    """True if during the thinking phase"""

class AgentToolFinishedPayload:
    """Payload of an ``agent_tool_finished`` stream event."""

    node_id: str
    """ID of the calling node"""
    tool_use_id: str
    """Matches the tool_use_id of AgentToolStarted"""
    agent_tool_name: str
    """Identifier of the Agent being called"""
    status: str
    """``"succeeded"`` / ``"failed"``"""
    started_at: int
    """Start time, Unix timestamp in seconds"""
    elapsed_time: float
    """Total duration in seconds"""
    error: str
    """Error description on failure"""
    tool_args: str
    """Call arguments as a JSON string"""
    outputs: Any | None
    """Result of the delegated Agent"""
    tool_type: str
    """Tool category"""
    tips: str
    """Progress text; may be empty"""
    tip_chips: list[str]
    """Short tags; may be empty"""
    is_thinking: bool
    """True if during the thinking phase"""

class QueryMaskedPayload:
    """
    Payload of a ``query_masked`` stream event — sensitive content in the
    user query was masked before processing. Display masked_query instead
    of the original query.
    """

    raw_query: str
    """The original user query"""
    masked_query: str
    """The masked query"""

class PlanChangedPayload:
    """Payload of a ``plan_changed`` stream event — the Agent created or
    updated its task plan."""

    node_id: str
    """ID of the planning node"""
    started_at: int
    """Time of the change, Unix timestamp in seconds"""
    outputs: Any | None
    """The current plan content"""
    tool_name: str
    """Identifies the planning tool"""

class ContextCompressStartedPayload:
    """
    Payload of a ``context_compress_started`` stream event, marking the
    start of a context-compression pass triggered by a long conversation.
    Unlike other events, the timestamp here is an RFC 3339 string.
    """

    started_at: str
    """Start time, RFC 3339"""
    inputs: Any | None
    """Compression input summary"""

class ContextCompressFinishedPayload:
    """
    Payload of a ``context_compress_finished`` stream event. Unlike other
    events, the timestamp here is an RFC 3339 string.
    """

    created_at: str
    """Finish time, RFC 3339"""
    inputs: Any | None
    """Compression input summary"""
    outputs: Any | None
    """Compression result summary"""

class ConversationStreamEvent:
    """
    One event observed while streaming
    AgentContext.conversation_streamed / continue_conversation_streamed (or
    the Async counterparts).

    A run always begins with ``kind == "chat_started"`` and ends with
    ``kind == "chat_finished"``. What happens in between depends on the
    outcome:

    - Succeeded: ``chat_started`` -> ``workflow_started`` ->
      ``thinking_started`` -> ``message`` (message_type == "think") ... ->
      ``node_tool_use_started`` / ``node_tool_use_finished`` ... ->
      ``thinking_finished`` -> ``message`` (message_type == "answer") ... ->
      ``workflow_finished`` (status == "succeeded") -> ``chat_finished``
    - Interrupted (the Agent needs your input; resume via
      ``continue_conversation_streamed``): ``chat_started`` ->
      ``workflow_started`` -> ... -> ``human_interaction_required`` ->
      ``chat_finished``. An interrupted run does **not** emit
      ``workflow_finished``, and resuming it does **not** emit
      ``workflow_started`` again.
    - Failed: ``chat_started`` -> ``workflow_started`` -> ... ->
      ``workflow_finished`` (status == "failed") -> ``chat_finished``

    ``kind`` is the discriminant — one of ``"chat_started"``,
    ``"workflow_started"``, ``"message"``, ``"ping"``,
    ``"thinking_started"``, ``"thinking_finished"``,
    ``"node_tool_use_started"``, ``"node_tool_use_finished"``,
    ``"subagent_started"``, ``"subagent_progress"``, ``"subagent_finished"``,
    ``"agent_tool_started"``, ``"agent_tool_progress"``,
    ``"agent_tool_finished"``, ``"human_interaction_required"``,
    ``"query_masked"``, ``"plan_changed"``, ``"context_compress_started"``,
    ``"context_compress_finished"``, ``"chat_finished"``,
    ``"workflow_finished"``, ``"chat_title_updated"``, ``"other"`` — and
    exactly one of the payload fields below sharing that name is set,
    matching ``kind`` — except ``"ping"``, a heartbeat with no payload, for
    which every payload field is ``None``.

    For a plain question-and-answer integration you only need to handle
    four kinds — everything else is optional progress display:
    ``"message"`` with ``message_type == "answer"`` (append ``text`` to the
    answer being displayed), ``"human_interaction_required"`` (show the
    questions and call ``continue_conversation`` /
    ``continue_conversation_streamed`` with the answers),
    ``"workflow_finished"`` (read the final outcome), and
    ``"chat_finished"`` (the stream is over).
    """

    kind: str
    """Discriminant: ``"chat_started"``, ``"workflow_started"``,
    ``"message"``, ``"ping"``, ``"thinking_started"``,
    ``"thinking_finished"``, ``"node_tool_use_started"``,
    ``"node_tool_use_finished"``, ``"subagent_started"``,
    ``"subagent_progress"``, ``"subagent_finished"``,
    ``"agent_tool_started"``, ``"agent_tool_progress"``,
    ``"agent_tool_finished"``, ``"human_interaction_required"``,
    ``"query_masked"``, ``"plan_changed"``, ``"context_compress_started"``,
    ``"context_compress_finished"``, ``"chat_finished"``,
    ``"workflow_finished"``, ``"chat_title_updated"``, or ``"other"``"""
    chat_started: ChatStartedPayload | None
    """Set when kind == "chat_started" """
    workflow_started: WorkflowStartedPayload | None
    """Set when kind == "workflow_started". Observed right after
    chat_started on every run seen so far. Not emitted when resuming an
    interrupted run."""
    message: MessagePayload | None
    """Set when kind == "message": an incremental piece of the answer"""
    thinking_started: ThinkingStartedPayload | None
    """Set when kind == "thinking_started": the Agent has entered the
    reasoning phase"""
    thinking_finished: ThinkingFinishedPayload | None
    """Set when kind == "thinking_finished": the reasoning phase is over"""
    node_tool_use_started: NodeToolUseStartedPayload | None
    """Set when kind == "node_tool_use_started": an ordinary tool call has
    started"""
    node_tool_use_finished: NodeToolUseFinishedPayload | None
    """Set when kind == "node_tool_use_finished": an ordinary tool call has
    ended"""
    subagent_started: SubagentStartedPayload | None
    """Set when kind == "subagent_started": the Agent has spawned a
    subagent to work on a sub-task"""
    subagent_progress: SubagentProgressPayload | None
    """Set when kind == "subagent_progress": the subagent has called one of
    its own tools"""
    subagent_finished: SubagentFinishedPayload | None
    """Set when kind == "subagent_finished": the subagent has finished its
    sub-task"""
    agent_tool_started: AgentToolStartedPayload | None
    """Set when kind == "agent_tool_started": the Agent has delegated to
    another Agent as a tool"""
    agent_tool_progress: AgentToolProgressPayload | None
    """Set when kind == "agent_tool_progress": the delegated Agent has
    called one of its own tools"""
    agent_tool_finished: AgentToolFinishedPayload | None
    """Set when kind == "agent_tool_finished": the delegated Agent's run has
    finished"""
    human_interaction_required: ConversationResponse | None
    """Set when kind == "human_interaction_required": the run is paused —
    the Agent needs more information or confirmation from you. Carries the
    same ConversationResponse shape as workflow_finished (status ==
    ConversationStatus.Interrupted, with interrupt set) — an interrupted
    run never emits workflow_finished at all, so this is the terminal event
    carrying the run's outcome for that case instead. Resume via
    continue_conversation / continue_conversation_streamed using
    ConversationResponse.interrupt."""
    query_masked: QueryMaskedPayload | None
    """Set when kind == "query_masked": sensitive content in the user query
    was masked before processing"""
    plan_changed: PlanChangedPayload | None
    """Set when kind == "plan_changed": the Agent created or updated its
    task plan"""
    context_compress_started: ContextCompressStartedPayload | None
    """Set when kind == "context_compress_started": a context-compression
    pass has started (long conversations trigger this)"""
    context_compress_finished: ContextCompressFinishedPayload | None
    """Set when kind == "context_compress_finished": the context-compression
    pass has finished"""
    chat_finished: ChatFinishedPayload | None
    """Set when kind == "chat_finished" """
    workflow_finished: ConversationResponse | None
    """Set when kind == "workflow_finished" (the run finished — succeeded or
    failed; never emitted for an interrupted run, see
    human_interaction_required). Carries the run's outcome, but isn't
    necessarily the last event of the stream — the server may still emit a
    few more housekeeping events (e.g. kind == "chat_title_updated") before
    actually closing the connection."""
    chat_title_updated: ChatTitleUpdatedPayload | None
    """Set when kind == "chat_title_updated" """
    other_event: str | None
    """Set when kind == "other": the SSE envelope's ``event`` field (the event
    type name)"""
    other: Any | None
    """Set when kind == "other": raw JSON payload of an event type not
    recognized by this SDK version"""

class ConversationStreamIter:
    """
    Blocking iterator of ConversationStreamEvent, returned by
    AgentContext.conversation_streamed / continue_conversation_streamed. Use
    with a plain ``for`` loop.
    """

    def __iter__(self) -> "ConversationStreamIter": ...
    def __next__(self) -> ConversationStreamEvent: ...

class AgentContext:
    """
    AI Agent conversation context.

    Examples:
        ::

            from longbridge.openapi import Config, AgentContext

            config = Config.from_env()
            ctx = AgentContext(config)

            workspaces = ctx.workspaces()
            agents = ctx.agents(workspaces.workspaces[0].id)
            resp = ctx.conversation(
                agents.agents[0].uid, "How has Tesla stock performed recently?"
            )
            print(resp)

            for event in ctx.conversation_streamed(
                agents.agents[0].uid, "How has Tesla stock performed recently?"
            ):
                print(event)
    """

    def __init__(self, config: "Config") -> None:
        """Create an AgentContext."""
        ...

    def workspaces(self) -> WorkspacesResponse:
        """List the Workspaces the current account belongs to."""
        ...

    def agents(
        self,
        workspace_id: str,
        page: int | None = None,
        limit: int | None = None,
        name: str | None = None,
    ) -> AgentsResponse:
        """
        List the Agents in the specified Workspace.

        Args:
            workspace_id: Workspace ID
            page: Page number, starts at 1
            limit: Page size
            name: Fuzzy search by Agent name
        """
        ...

    def public_agents(
        self,
        page: int | None = None,
        limit: int | None = None,
        name: str | None = None,
    ) -> AgentsResponse:
        """
        List all publicly available Agents on the platform (the Explore
        catalog). Not scoped to a Workspace.

        Args:
            page: Page number, starts at 1
            limit: Page size
            name: Fuzzy search by Agent name
        """
        ...

    def conversation(
        self,
        agent_id: str,
        query: str,
        chat_uid: str | None = None,
        parent_message_id: str | None = None,
    ) -> ConversationResponse:
        """
        Start a conversation with the specified Agent, blocking until the run
        succeeds, is interrupted, or fails.

        Args:
            agent_id: Agent UID
            query: The question to ask
            chat_uid: Continue an existing conversation instead of starting a
                new one
            parent_message_id: ``message_id`` from a previous response. Pass it
                when asking a follow-up in an existing conversation to attach
                the new message after the specified one, keeping the message
                stream in order. Only valid together with ``chat_uid``, the
                parent message must belong to that conversation, and it must not
                be set for a new conversation
        """
        ...

    def continue_conversation(
        self,
        agent_id: str,
        chat_uid: str,
        message_id: str,
        answers_by_tool_call: dict[str, dict[str, str]],
    ) -> ConversationResponse:
        """
        Resume an interrupted conversation, blocking until the run succeeds,
        is interrupted again, or fails.

        Args:
            agent_id: Agent UID
            chat_uid: Conversation identifier, from ConversationResponse.chat_uid
            message_id: ID of the paused message, from
                ConversationResponse.message_id
            answers_by_tool_call: Answers keyed by ``tool_call_id`` (from
                ConversationResponse.interrupt), each value a map of question
                text to answer
        """
        ...

    def conversation_streamed(
        self,
        agent_id: str,
        query: str,
        chat_uid: str | None = None,
        parent_message_id: str | None = None,
    ) -> Iterator[ConversationStreamEvent]:
        """
        Start a conversation with the specified Agent, returning an iterator
        of run-progress events. A ConversationStreamEvent with
        ``kind == "workflow_finished"`` carries the run's outcome, but isn't
        necessarily the last item — the server may still emit a few more
        housekeeping events (e.g. ``kind == "chat_title_updated"``) before
        actually closing the connection, so keep iterating to the end rather
        than stopping as soon as you see it.

        Args:
            agent_id: Agent UID
            query: The question to ask
            chat_uid: Continue an existing conversation instead of starting a
                new one
            parent_message_id: ``message_id`` from a previous response; see
                ``conversation`` for the exact semantics
        """
        ...

    def continue_conversation_streamed(
        self,
        agent_id: str,
        chat_uid: str,
        message_id: str,
        answers_by_tool_call: dict[str, dict[str, str]],
    ) -> Iterator[ConversationStreamEvent]:
        """
        Resume an interrupted conversation, returning an iterator of
        run-progress events.

        Args:
            agent_id: Agent UID
            chat_uid: Conversation identifier, from ConversationResponse.chat_uid
            message_id: ID of the paused message, from
                ConversationResponse.message_id
            answers_by_tool_call: Answers keyed by ``tool_call_id`` (from
                ConversationResponse.interrupt), each value a map of question
                text to answer
        """
        ...

class AsyncConversationStreamIter:
    """
    Async iterator of ConversationStreamEvent, returned (once awaited) by
    AsyncAgentContext.conversation_streamed / continue_conversation_streamed.
    Use with ``async for``.
    """

    def __aiter__(self) -> "AsyncConversationStreamIter": ...
    async def __anext__(self) -> ConversationStreamEvent: ...

class AsyncAgentContext:
    """
    Async AI Agent conversation context for use with asyncio. Create via
    AsyncAgentContext.create(config); all I/O methods return awaitables.

    Examples:
        ::

            import asyncio
            from longbridge.openapi import Config, AsyncAgentContext

            async def main():
                config = Config.from_env()
                ctx = AsyncAgentContext.create(config)

                workspaces = await ctx.workspaces()
                agents = await ctx.agents(workspaces.workspaces[0].id)
                resp = await ctx.conversation(
                    agents.agents[0].uid, "How has Tesla stock performed recently?"
                )
                print(resp)

                stream = await ctx.conversation_streamed(
                    agents.agents[0].uid, "How has Tesla stock performed recently?"
                )
                async for event in stream:
                    print(event)

            asyncio.run(main())
    """

    @classmethod
    def create(
        cls: Type[AsyncAgentContext], config: Config
    ) -> AsyncAgentContext:
        """Create an async AI Agent context."""
        ...

    def workspaces(self) -> Awaitable[WorkspacesResponse]:
        """List the Workspaces the current account belongs to. Returns
        awaitable."""
        ...

    def agents(
        self,
        workspace_id: str,
        page: int | None = None,
        limit: int | None = None,
        name: str | None = None,
    ) -> Awaitable[AgentsResponse]:
        """
        List the Agents in the specified Workspace. Returns awaitable.

        Args:
            workspace_id: Workspace ID
            page: Page number, starts at 1
            limit: Page size
            name: Fuzzy search by Agent name
        """
        ...

    def public_agents(
        self,
        page: int | None = None,
        limit: int | None = None,
        name: str | None = None,
    ) -> Awaitable[AgentsResponse]:
        """
        List all publicly available Agents on the platform (the Explore
        catalog). Not scoped to a Workspace. Returns awaitable.

        Args:
            page: Page number, starts at 1
            limit: Page size
            name: Fuzzy search by Agent name
        """
        ...

    def conversation(
        self,
        agent_id: str,
        query: str,
        chat_uid: str | None = None,
        parent_message_id: str | None = None,
    ) -> Awaitable[ConversationResponse]:
        """
        Start a conversation with the specified Agent, blocking until the run
        succeeds, is interrupted, or fails. Returns awaitable.

        Args:
            agent_id: Agent UID
            query: The question to ask
            chat_uid: Continue an existing conversation instead of starting a
                new one
            parent_message_id: ``message_id`` from a previous response. Pass it
                when asking a follow-up in an existing conversation to attach
                the new message after the specified one, keeping the message
                stream in order. Only valid together with ``chat_uid``, the
                parent message must belong to that conversation, and it must not
                be set for a new conversation
        """
        ...

    def continue_conversation(
        self,
        agent_id: str,
        chat_uid: str,
        message_id: str,
        answers_by_tool_call: dict[str, dict[str, str]],
    ) -> Awaitable[ConversationResponse]:
        """
        Resume an interrupted conversation, blocking until the run succeeds,
        is interrupted again, or fails. Returns awaitable.

        Args:
            agent_id: Agent UID
            chat_uid: Conversation identifier, from ConversationResponse.chat_uid
            message_id: ID of the paused message, from
                ConversationResponse.message_id
            answers_by_tool_call: Answers keyed by ``tool_call_id`` (from
                ConversationResponse.interrupt), each value a map of question
                text to answer
        """
        ...

    def conversation_streamed(
        self,
        agent_id: str,
        query: str,
        chat_uid: str | None = None,
        parent_message_id: str | None = None,
    ) -> Awaitable[AsyncConversationStreamIter]:
        """
        Start a conversation with the specified Agent. Returns an awaitable
        that resolves to an AsyncConversationStreamIter; use ``async for`` on
        it to consume run-progress events.

        Args:
            agent_id: Agent UID
            query: The question to ask
            chat_uid: Continue an existing conversation instead of starting a
                new one
            parent_message_id: ``message_id`` from a previous response; see
                ``conversation`` for the exact semantics
        """
        ...

    def continue_conversation_streamed(
        self,
        agent_id: str,
        chat_uid: str,
        message_id: str,
        answers_by_tool_call: dict[str, dict[str, str]],
    ) -> Awaitable[AsyncConversationStreamIter]:
        """
        Resume an interrupted conversation. Returns an awaitable that resolves
        to an AsyncConversationStreamIter; use ``async for`` on it to consume
        run-progress events.

        Args:
            agent_id: Agent UID
            chat_uid: Conversation identifier, from ConversationResponse.chat_uid
            message_id: ID of the paused message, from
                ConversationResponse.message_id
            answers_by_tool_call: Answers keyed by ``tool_call_id`` (from
                ConversationResponse.interrupt), each value a map of question
                text to answer
        """
        ...
